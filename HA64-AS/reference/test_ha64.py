
import sys
import unittest
from pathlib import Path

sys.path.insert(
    0,
    str(Path(__file__).resolve().parents[1] / "reference")
)

from ha64 import *

def program(*words):
    return b"".join(
        (word & 0xffffffff).to_bytes(4, "little")
        for word in words
    )

class TestHA64(unittest.TestCase):

    def machine(self, *words):
        machine = Machine()
        machine.load(0, program(*words))
        return machine

    def test_add(self):
        m = self.machine(
            enc_i(0x10, 1, 0, 7),
            enc_i(0x10, 2, 0, 9),
            enc_r(0x00, 3, 1, 2)
        )

        for _ in range(3):
            m.step()

        self.assertEqual(m.x[3], 16)

    def test_sub(self):
        m = self.machine(
            enc_i(0x10, 1, 0, 10),
            enc_i(0x10, 2, 0, 3),
            enc_r(0x01, 3, 1, 2)
        )

        for _ in range(3):
            m.step()

        self.assertEqual(m.x[3], 7)

    def test_signed_immediate(self):
        m = self.machine(enc_i(0x10, 1, 0, -1))
        m.step()

        self.assertEqual(m.x[1], MASK)

    def test_x0(self):
        m = self.machine(
            enc_i(0x10, 0, 0, 123)
        )

        m.step()

        self.assertEqual(m.x[0], 0)

    def test_branch(self):
        m = self.machine(
            enc_i(0x10, 1, 0, 5),
            enc_i(0x10, 2, 0, 5),
            enc_b(0x30, 1, 2, 8),
            enc_i(0x10, 3, 0, 1),
            enc_i(0x10, 3, 0, 2)
        )

        for _ in range(4):
            m.step()

        self.assertEqual(m.x[3], 2)

    def test_jal(self):
        m = self.machine(
            enc_j(0x38, 1, 8),
            enc_i(0x10, 2, 0, 1),
            enc_i(0x10, 2, 0, 2)
        )

        m.step()
        m.step()

        self.assertEqual(m.x[1], 4)
        self.assertEqual(m.x[2], 2)

    def test_store_and_load(self):
        m = self.machine(
            enc_i(0x10, 1, 0, 64),
            enc_i(0x10, 2, 0, 0x1234),
            enc_s(0x2a, 1, 2, 0),
            enc_i(0x22, 3, 1, 0)
        )

        for _ in range(4):
            m.step()

        self.assertEqual(m.x[3], 0x1234)
        self.assertEqual(
            bytes(m.mem[64:68]),
            b"\x34\x12\x00\x00"
        )

    def test_misaligned_store(self):
        m = self.machine(
            enc_i(0x10, 1, 0, 65),
            enc_i(0x10, 2, 0, 7),
            enc_s(0x2a, 1, 2, 0)
        )

        m.step()
        m.step()

        with self.assertRaises(Trap):
            m.step()

        self.assertEqual(
            bytes(m.mem[65:69]),
            b"\x00\x00\x00\x00"
        )

    def test_out_of_bounds_load(self):
        m = Machine(ram_size=128)

        m.load(
            0,
            program(
                enc_i(0x10, 1, 0, 128),
                enc_i(0x22, 2, 1, 0)
            )
        )

        m.step()

        with self.assertRaises(Trap):
            m.step()

    def test_illegal_instruction(self):
        m = self.machine(0x7e << 25)

        with self.assertRaises(Trap):
            m.step()

if __name__ == "__main__":
    unittest.main()
