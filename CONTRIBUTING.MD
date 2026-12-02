# Contributing to `.lightly Haiku`

Thank you for considering contributing to `.lightly Haiku`.

Haiku is an ambitious hardware and software architecture project. Contributions should prioritise architectural correctness, reproducibility, maintainability and technical documentation.

## 1. Contribution principles

All contributions should:

- Have a clear technical purpose.
- Follow existing architectural conventions.
- Include appropriate documentation.
- Avoid unnecessary dependencies.
- Include tests where practical.
- Preserve existing functionality unless a deliberate change is proposed.
- Respect all applicable third-party licences.

## 2. What can be contributed?

The project welcomes contributions in the following areas:

| Area | Examples |
|---|---|
| CPU architecture | ISA documentation, datapath implementations |
| GPU architecture | SIMT execution, scheduling, rasterisation |
| Memory | Addressing, arbitration, coherency |
| Firmware | Boot infrastructure, hardware initialisation |
| Translation | x86-64, AArch64, common IR |
| Virtual hardware | Storage, PCI, networking, display |
| Tooling | Assemblers, compilers, debugging |
| Documentation | Specifications, diagrams, technical explanations |
| Testing | Conformance tests, simulation and verification |

## 3. Before contributing

1. Check existing issues and pull requests.
2. Discuss substantial architectural changes before implementing them.
3. Follow the repository's coding conventions.
4. Keep changes focused.
5. Document any compatibility implications.
6. Identify external dependencies and their licences.

## 4. Pull request requirements

A pull request should contain:

- A descriptive title.
- A summary of the changes.
- The technical motivation.
- Relevant testing information.
- Documentation updates where appropriate.
- References to related issues.

For hardware-related changes, include simulation results or verification evidence where available.

For architectural changes, explain any implications for the ISA, ABI, firmware interfaces or virtual hardware.

## 5. Third-party code

Contributors must not submit code they do not have the right to contribute.

Do not submit:

- Proprietary code without permission.
- Decompiled or leaked proprietary firmware.
- Code copied from incompatible licences.
- Unauthorised vendor documentation or confidential material.

Disclose dependencies and relevant licence information.

The project may reject contributions that introduce licensing conflicts.

## 6. Contributor Licence Agreement (CLA)

To preserve the project's ability to offer separate commercial licences, contributors must agree to the following terms before their contributions are accepted.

### Contributor declaration

By submitting a contribution and explicitly accepting this agreement, you confirm that:

1. You are legally entitled to submit the contribution.
2. The contribution is your original work, or you have permission to submit it.
3. You have identified relevant third-party materials.
4. Your contribution does not knowingly infringe another party's intellectual property rights.

### Copyright ownership

You retain ownership of the copyright in your contribution.

This agreement does not automatically assign your copyright to `.lightly`.

### Copyright licence grant

You grant the `.lightly` project owner and its authorised successors a perpetual, worldwide, non-exclusive, royalty-free, irrevocable licence, to the maximum extent permitted by applicable law, to:

- Reproduce your contribution.
- Modify your contribution.
- Create derivative works.
- Distribute your contribution.
- Publicly display and perform your contribution where applicable.
- Include your contribution in the Project.
- Distribute the Project under the project's source-available licence.
- License the Project, including your contribution, under separate commercial agreements.
- Sublicense these rights to commercial partners and manufacturers.

This grant is intended to allow the project owner to offer commercial licences without requiring a separate permission from every contributor for every commercial agreement.

You retain the right to use, modify and distribute your own contribution, subject to any rights belonging to other parties.

### Patent licence grant

To the extent you own or control patent rights necessarily infringed by your contribution alone or by its combination with the Project, you grant the project owner and recipients of the Project a perpetual, worldwide, non-exclusive, royalty-free patent licence to make, have made, use, offer to sell, sell, import and otherwise transfer the contribution.

This grant does not extend to unrelated inventions or patent claims not necessarily infringed by the contribution.

### No obligation to accept

The project owner is not obligated to accept, merge, maintain or distribute any contribution.

### Contributor attribution

The project may identify contributors in:

- Commit history.
- Contributor records.
- Release documentation.
- Copyright notices.
- Project acknowledgements.

### Agreement acceptance

A contributor must explicitly confirm acceptance of the CLA before their contribution is merged.

For example, the project may require a signed CLA or an approved electronic acceptance process.

Submitting a pull request alone should not be treated as acceptance unless the project has established a legally valid acceptance process.

## 7. Contributors under 18

Contributors who are under 18 should obtain appropriate parent or guardian involvement before entering into the CLA. The project may require additional confirmation before accepting their contributions.

## 8. Code review

Contributions may be reviewed for:

- Correctness.
- Security.
- Performance.
- Architectural compatibility.
- Maintainability.
- Licensing compatibility.
- Documentation quality.

A contribution may be requested to change or be rejected.

## 9. Licensing

The Project is distributed under the `.lightly Haiku` Source-Available Licence.

Contributions accepted under the CLA may also be included in separately licensed commercial distributions.

See:

- `LICENSE`
- `COMMERCIAL-LICENSING.md`

## 10. Final principle

Contribute code that can be understood, tested, maintained and independently verified.

Haiku is intended to become a coherent computing platform, not simply a collection of unrelated hardware and software components.

**Build carefully. Document thoroughly. Verify everything.**