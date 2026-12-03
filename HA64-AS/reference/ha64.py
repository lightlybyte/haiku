
MASK = (1 << 64) - 1

class Trap(Exception):
    def __init__(self, cause, pc, detail=""):
        self.cause = cause
        self.pc = pc
        self.detail = detail
        super().__init__(f"{cause} at {pc:#x}: {detail}")

def sext(value, bits):
    value &= (1 << bits) - 1
    sign = 1 << (bits - 1)
    return value - (1 << bits) if value & sign else value

def u64(value):
    return value & MASK

def s64(value):
    return sext(value, 64)

def enc_r(op, rd=0, rs1=0, rs2=0):
    return (
        (op << 25) |
        (rd << 20) |
        (rs1 << 15) |
        (rs2 << 10)
    )

def enc_i(op, rd, rs1, imm):
    if not -16384 <= imm <= 16383:
        raise ValueError("Immediate outside signed 15-bit range")

    return (
        (op << 25) |
        (rd << 20) |
        (rs1 << 15) |
        (imm & 0x7fff)
    )

def enc_s(op, rs1, rs2, imm):
    if not -16384 <= imm <= 16383:
        raise ValueError("Immediate outside signed 15-bit range")

    return (
        (op << 25) |
        (rs1 << 20) |
        (rs2 << 15) |
        (imm & 0x7fff)
    )

def enc_b(op, rs1, rs2, offset):
    if not -16384 <= offset <= 16383:
        raise ValueError("Branch offset outside signed 15-bit range")

    if offset % 4:
        raise ValueError("Branch offset must be 4-byte aligned")

    return (
        (op << 25) |
        (rs1 << 20) |
        (rs2 << 15) |
        (offset & 0x7fff)
    )

def enc_j(op, rd, offset):
    if not -(1 << 19) <= offset < (1 << 19):
        raise ValueError("Jump offset outside signed 20-bit range")

    if offset % 4:
        raise ValueError("Jump offset must be 4-byte aligned")

    return (
        (op << 25) |
        (rd << 20) |
        (offset & 0xfffff)
    )

class Machine:
    def __init__(self, ram_size=65536, reset_pc=0):
        self.mem = bytearray(ram_size)
        self.x = [0] * 32
        self.pc = reset_pc
        self.priv = 2
        self.hstatus = 0
        self.hcause = 0
        self.hepc = 0
        self.htval = 0
        self.htvec = 0
        self.halted = False
        self.steps = 0

    def load(self, address, data):
        if address < 0 or address + len(data) > len(self.mem):
            raise ValueError("Image outside RAM")

        self.mem[address:address + len(data)] = data

    def fetch(self):
        if self.pc & 3:
            raise Trap("InstructionAddressMisaligned", self.pc)

        if self.pc < 0 or self.pc + 4 > len(self.mem):
            raise Trap("InstructionAccessFault", self.pc)

        return int.from_bytes(
            self.mem[self.pc:self.pc + 4],
            "little"
        )

    def read(self, address, size, pc):
        if address % size:
            raise Trap("LoadAddressMisaligned", pc, hex(address))

        if address < 0 or address + size > len(self.mem):
            raise Trap("LoadAccessFault", pc, hex(address))

        return int.from_bytes(
            self.mem[address:address + size],
            "little"
        )

    def write(self, address, size, value, pc):
        if address % size:
            raise Trap("StoreAddressMisaligned", pc, hex(address))

        if address < 0 or address + size > len(self.mem):
            raise Trap("StoreAccessFault", pc, hex(address))

        data = (value & ((1 << (size * 8)) - 1)).to_bytes(
            size, "little"
        )

        self.mem[address:address + size] = data

    def write_reg(self, index, value):
        if index != 0:
            self.x[index] = u64(value)

    def step(self):
        pc = self.pc
        word = self.fetch()

        opcode = (word >> 25) & 0x7f

        rd = (word >> 20) & 31
        rs1 = (word >> 15) & 31
        rs2 = (word >> 10) & 31

        imm15 = sext(word, 15)
        next_pc = pc + 4

        a = self.x[rs1]
        b = self.x[rs2]

        if opcode == 0x7f:
            if pc + 8 > len(self.mem):
                raise Trap("InstructionAccessFault", pc)

            raise Trap(
                "IllegalInstruction",
                pc,
                "Unsupported extended instruction"
            )

        if opcode in range(0x00, 0x0b):
            if word & 0x3ff:
                raise Trap("IllegalInstruction", pc, "Reserved bits")

            shift = b & 63

            if opcode == 0x00:
                result = a + b
            elif opcode == 0x01:
                result = a - b
            elif opcode == 0x02:
                result = a & b
            elif opcode == 0x03:
                result = a | b
            elif opcode == 0x04:
                result = a ^ b
            elif opcode == 0x05:
                if rs2 != 0:
                    raise Trap("IllegalInstruction", pc)
                result = ~a
            elif opcode == 0x06:
                result = a << shift
            elif opcode == 0x07:
                result = a >> shift
            elif opcode == 0x08:
                result = s64(a) >> shift
            elif opcode == 0x09:
                result = int(s64(a) < s64(b))
            else:
                result = int(a < b)

            self.write_reg(rd, result)

        elif opcode in range(0x10, 0x17):
            value = word & 0x7fff

            if opcode == 0x10:
                result = a + sext(value, 15)
            elif opcode == 0x11:
                result = a & value
            elif opcode == 0x12:
                result = a | value
            elif opcode == 0x13:
                result = a ^ value
            elif opcode == 0x14:
                result = a << (value & 63)
            elif opcode == 0x15:
                result = a >> (value & 63)
            else:
                result = s64(a) >> (value & 63)

            self.write_reg(rd, result)

        elif opcode in range(0x20, 0x27):
            address = u64(a + imm15)

            sizes = {
                0x20: 1,
                0x21: 2,
                0x22: 4,
                0x23: 8,
                0x24: 1,
                0x25: 2,
                0x26: 4
            }

            size = sizes[opcode]
            value = self.read(address, size, pc)

            if opcode in (0x24, 0x25, 0x26):
                value = sext(value, size * 8)

            self.write_reg(rd, value)

        elif opcode in range(0x28, 0x2c):
            base = (word >> 20) & 31
            source = (word >> 15) & 31

            sizes = {
                0x28: 1,
                0x29: 2,
                0x2a: 4,
                0x2b: 8
            }

            self.write(
                u64(self.x[base] + imm15),
                sizes[opcode],
                self.x[source],
                pc
            )

        elif opcode in range(0x30, 0x36):
            lhs = self.x[(word >> 20) & 31]
            rhs = self.x[(word >> 15) & 31]

            conditions = {
                0x30: lhs == rhs,
                0x31: lhs != rhs,
                0x32: s64(lhs) < s64(rhs),
                0x33: s64(lhs) >= s64(rhs),
                0x34: lhs < rhs,
                0x35: lhs >= rhs
            }

            if conditions[opcode]:
                next_pc = pc + imm15

        elif opcode == 0x38:
            offset = sext(word & 0xfffff, 20)
            self.write_reg(rd, pc + 4)
            next_pc = pc + offset

        elif opcode == 0x39:
            target = u64(a + imm15) & ~3
            self.write_reg(rd, pc + 4)
            next_pc = target

        elif opcode == 0x3a:
            level = {0: "U", 1: "S", 2: "M"}[self.priv]
            raise Trap(f"EnvironmentCallFrom{level}", pc)

        elif opcode == 0x3b:
            raise Trap("Breakpoint", pc)

        elif opcode in (0x3c, 0x3d):
            if word & 0x1ffffff:
                raise Trap("IllegalInstruction", pc)

        elif opcode == 0x3e:
            if self.priv != 2:
                raise Trap("PrivilegeViolation", pc)

            self.priv = self.hstatus & 3
            next_pc = self.hepc

        elif opcode == 0x3f:
            raise Trap("IllegalInstruction", pc, "SRET unsupported")

        else:
            raise Trap(
                "IllegalInstruction",
                pc,
                f"Unknown opcode {opcode:#x}"
            )

        self.pc = next_pc
        self.x[0] = 0
        self.steps += 1

    def run(self, max_steps=100000):
        for _ in range(max_steps):
            self.step()

        raise TimeoutError("Instruction limit exceeded")
