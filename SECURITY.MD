# Security Policy
## `.lightly Haiku`

**Policy version:** 1.0  
**Project:** `.lightly Haiku`  
**Applies to:** Hardware architecture, firmware, translation runtime, virtual devices and associated software.

---

## 1. Security commitment

Security is a fundamental engineering requirement of `.lightly Haiku`.

The project aims to develop a computing platform with clearly defined security boundaries between:

- Physical hardware.
- Native processor execution.
- Firmware.
- Architecture translation.
- Virtual machines.
- Guest operating systems.
- Virtual devices.
- Manufacturer extensions.

Security vulnerabilities affecting any of these components should be reported responsibly and investigated before public disclosure where practical.

The project does not currently claim production-grade security certification.

## 2. Supported versions

Security fixes are prioritised according to the development status of each release.

| Version | Security support |
|---|---|
| Active development branch | Best-effort security fixes |
| Latest tagged release | Security review and applicable fixes |
| Older releases | No guaranteed support |
| Experimental builds | No guaranteed support |

Development builds may contain incomplete security mechanisms.

Users should not deploy experimental firmware or translation components in security-critical environments.

## 3. Reporting a vulnerability

**Do not publicly disclose an exploitable vulnerability through GitHub Issues or Discussions.**

Report vulnerabilities privately through GitHub's private vulnerability reporting feature, if enabled for the repository.

If private reporting is unavailable, contact the project maintainers through the repository's designated security contact channel.

### Include the following information

- Affected component.
- Affected version or commit.
- Vulnerability classification, if known.
- Technical description.
- Reproduction steps.
- Proof-of-concept material, where appropriate.
- Potential impact.
- Suggested mitigation, if available.

A minimal reproduction is preferable to a speculative report.

### Reporting expectations

Researchers should:

- Avoid accessing systems without authorisation.
- Avoid modifying or deleting data.
- Avoid disrupting services.
- Avoid testing against third-party infrastructure without permission.
- Avoid publishing exploit details before coordinated disclosure.
- Avoid collecting unnecessary personal information.

The project asks researchers to allow reasonable time for investigation and remediation.

## 4. Security-sensitive components

The following components are considered particularly security-sensitive.

### 4.1 Physical firmware

Potential vulnerability classes:

- Unauthenticated firmware updates.
- Firmware image tampering.
- Boot-chain compromise.
- Incorrect memory initialisation.
- Unsafe module loading.
- Privilege escalation.
- Improper hardware configuration.
- Insecure persistent configuration storage.

Security objectives:

- [ ] Firmware integrity verification.
- [ ] Authenticated firmware updates.
- [ ] Signed firmware modules.
- [ ] Secure boot-chain design.
- [ ] Firmware rollback protection.
- [ ] Safe configuration handling.
- [ ] Recovery and firmware restoration mechanisms.

### 4.2 `.lightly BIOS` runtime

Potential vulnerability classes:

- Arbitrary native code execution.
- Runtime module injection.
- Privilege escalation.
- Unsafe memory access.
- Insecure runtime loading.
- Improper isolation between firmware components.

Security objectives:

- [ ] Module authentication.
- [ ] Module integrity verification.
- [ ] Explicit module permissions.
- [ ] Runtime memory protection.
- [ ] Controlled extension interfaces.
- [ ] Versioned firmware ABI.
- [ ] Runtime integrity checks.

### 4.3 Architecture translation

The x86-64 and AArch64 translation environments process instructions supplied by guest operating systems.

Incorrect translation or state management may introduce security vulnerabilities.

Potential vulnerability classes:

- Guest-to-host privilege escalation.
- Invalid instruction decoding.
- Incorrect privilege-level emulation.
- Host memory corruption.
- Incorrect exception handling.
- Translation-cache corruption.
- Unsafe self-modifying code handling.
- Incorrect atomic instruction semantics.
- Memory-ordering violations.
- Incorrect virtual MMU behaviour.

Security objectives:

- [ ] Validate guest instruction decoding.
- [ ] Validate privileged instruction handling.
- [ ] Isolate guest architectural state.
- [ ] Validate guest memory accesses.
- [ ] Protect host memory.
- [ ] Validate translation-cache invalidation.
- [ ] Verify atomic-operation semantics.
- [ ] Test exception and interrupt boundaries.
- [ ] Fuzz instruction decoders.
- [ ] Test malformed guest binaries.

### 4.4 Virtual hardware

Virtual hardware provides an interface between guest operating systems and the host environment.

Potential vulnerability classes:

- Malformed device requests.
- Buffer overflows.
- Integer overflows.
- DMA isolation failures.
- Invalid DMA mappings.
- Device emulation vulnerabilities.
- Virtual interrupt injection.
- Host filesystem access through virtual storage.
- Unsafe device passthrough.

Security objectives:

- [ ] Validate virtual-device inputs.
- [ ] Implement bounds checking.
- [ ] Isolate virtual DMA operations.
- [ ] Validate device configuration requests.
- [ ] Restrict guest access to host resources.
- [ ] Implement controlled passthrough.
- [ ] Fuzz virtual device interfaces.

### 4.5 Manufacturer extensions

Manufacturer-provided modules may introduce additional attack surfaces.

Security objectives:

- [ ] Define extension permissions.
- [ ] Authenticate privileged extensions.
- [ ] Validate module metadata.
- [ ] Establish module compatibility requirements.
- [ ] Separate trusted and untrusted components.
- [ ] Document manufacturer security responsibilities.

## 5. Security testing

Security testing should be integrated into the development lifecycle.

Potential testing methods include:

| Method | Purpose |
|---|---|
| Unit testing | Validate individual components |
| Fuzzing | Discover malformed-input vulnerabilities |
| Differential testing | Compare translation against reference behaviour |
| Property testing | Verify architectural invariants |
| Static analysis | Identify potentially unsafe code |
| Dynamic analysis | Detect runtime errors |
| Memory sanitisation | Detect memory corruption |
| Formal verification | Prove selected architectural properties |
| Penetration testing | Evaluate security boundaries |

Security-sensitive changes should include relevant regression tests.

### Translation-specific testing

Translation correctness is a security requirement.

Where practical, guest instruction execution should be compared against a trusted architectural reference.

Tests should cover:

- Integer arithmetic.
- Floating-point operations.
- SIMD instructions.
- Exceptions.
- Privileged operations.
- Memory accesses.
- Atomic operations.
- Interrupt delivery.
- Self-modifying code.
- Multicore execution.

## 6. Vulnerability severity

Reports should be assessed according to their actual impact.

| Severity | Example |
|---|---|
| Critical | Unrestricted guest-to-host compromise |
| High | Host privilege escalation or major isolation failure |
| Medium | Restricted memory corruption or denial of service |
| Low | Limited information disclosure or minor security weakness |
| Informational | Hardening recommendation without demonstrated exploitability |

Severity classification is provisional and may change as additional evidence becomes available.

## 7. Coordinated disclosure

The project intends to follow coordinated vulnerability disclosure.

A typical process is:

1. Receive the private report.
2. Acknowledge receipt.
3. Reproduce and investigate the vulnerability.
4. Determine affected components and versions.
5. Develop and test a fix.
6. Prepare a security advisory.
7. Release the fix and relevant documentation.
8. Coordinate public disclosure with the reporter.

The project aims to acknowledge reports within seven calendar days where practical.

Disclosure timelines may be adjusted depending on severity, exploitability and remediation complexity.

## 8. Security advisories

Confirmed vulnerabilities should be documented through GitHub Security Advisories where available.

Advisories should include:

- Vulnerability description.
- Affected versions.
- Severity assessment.
- Security impact.
- Remediation instructions.
- Fixed versions or commits.
- Relevant references.

Exploit details should be limited where publication would create unnecessary risk.

## 9. Dependencies and third-party components

Third-party software introduces additional security and licensing responsibilities.

The project aims to:

- Track third-party dependencies.
- Monitor known security advisories.
- Review dependency updates.
- Avoid unnecessary dependencies.
- Record relevant licence information.
- Investigate vulnerabilities in incorporated components.

No third-party component should be assumed secure merely because it is widely used.

## 10. Security limitations

`.lightly Haiku` is an actively developing architecture.

The existence of a security policy does not imply that:

- All security features are implemented.
- Guest isolation is production-ready.
- Firmware is certified.
- Translation is free from exploitable defects.
- Virtual hardware is safe for untrusted workloads.
- Manufacturer extensions are inherently trustworthy.

Security guarantees must be supported by implementation, testing and independent verification.

## 11. Research and responsible disclosure

Security researchers are encouraged to investigate the architecture within authorised testing environments.

The project welcomes:

- Vulnerability reports.
- Security reviews.
- Fuzzing contributions.
- Formal verification work.
- Threat-model improvements.
- Reproducible security tests.
- Defensive implementation improvements.

Researchers must respect applicable laws and avoid unauthorised access or disruption.

## 12. Contact

For security reports, use the repository's private vulnerability reporting mechanism.

Do not publish sensitive vulnerability information in public issue trackers.

If no private reporting mechanism is available, contact the project maintainers through the official repository contact channel.

---

**Security is an architectural property, not a feature added at the end.**

`.lightly Haiku`