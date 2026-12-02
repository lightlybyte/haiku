# Accessibility

**Project:** `.lightly Haiku`  
**Document:** Accessibility Policy  
**Status:** Proposed  
**Version:** 1.0

## 1. Purpose

The `.lightly Haiku` project aims to make its hardware platform, firmware, software interfaces and documentation usable by as many people as reasonably possible, including people with disabilities.

Accessibility is an engineering requirement, not an optional visual enhancement.

This document establishes accessibility principles and development expectations for the project.

## 2. Scope

This policy applies to:

- `.lightly BIOS` and its firmware interfaces.
- Boot menus and boot configuration utilities.
- Hardware diagnostics and configuration tools.
- Developer utilities and command-line interfaces.
- Documentation, installation instructions and technical references.
- Graphical interfaces developed as part of the project.
- Manufacturer-provided extensions and integrations, where applicable.

It does not guarantee that third-party operating systems or applications running through architecture translation will meet these requirements.

## 3. Accessibility principles

The project follows these principles:

1. **Perceivable:** Information must not rely exclusively on a single sensory channel.
2. **Operable:** Interfaces should support different input methods.
3. **Understandable:** Instructions, error messages and controls should be clear and consistent.
4. **Robust:** Interfaces should use documented, predictable behaviour and support assistive technologies where applicable.

Where practical, user-facing graphical interfaces should target WCAG 2.2 Level AA.

## 4. Visual accessibility

Graphical interfaces should:

- Maintain sufficient text and interface contrast.
- Avoid communicating important information through colour alone.
- Support text scaling where the display environment permits.
- Use readable typography and consistent spacing.
- Provide visible keyboard focus indicators.
- Avoid unnecessary flashing, flickering and rapidly changing content.
- Provide clear labels for icons and controls.
- Support high-contrast presentation modes where feasible.

Colour combinations must be evaluated for contrast rather than selected solely for appearance.

## 5. Keyboard and input accessibility

Firmware menus and project-developed utilities should provide keyboard navigation wherever practical.

Expected behaviour includes:

- Predictable focus order.
- Visible focus indicators.
- Keyboard-accessible controls.
- Documented keyboard shortcuts.
- No mandatory mouse interaction for essential operations.
- Clear feedback when an action is accepted or rejected.

Alternative input methods should be considered when designing future interfaces.

## 6. Screen readers and assistive technology

Where the underlying interface technology supports it, graphical applications should expose:

- Accessible control names.
- Roles and states.
- Meaningful reading order.
- Descriptive error messages.
- Status updates.
- Alternative text for meaningful graphics.

Firmware environments with limited accessibility support should document their limitations and provide alternative access methods where feasible.

## 7. Audio accessibility

Audio must not be the only means of communicating essential system information.

Where audio feedback is used:

- Important alerts should also have a visual or textual equivalent.
- Users should be able to adjust or disable non-essential sounds.
- Critical warnings should remain available through another accessible channel.

## 8. Documentation accessibility

Project documentation should:

- Use a logical heading hierarchy.
- Provide descriptive link text.
- Include text alternatives for meaningful diagrams.
- Avoid screenshots as the sole source of instructions.
- Use readable code examples.
- Explain technical abbreviations when first introduced.
- Maintain clear language without unnecessarily removing technical precision.

Documents should remain usable with keyboard navigation and assistive reading software where supported by their format.

## 9. Developer accessibility

Development tools should aim to:

- Produce readable diagnostic output.
- Avoid relying exclusively on colour-coded terminal messages.
- Provide meaningful error descriptions.
- Support keyboard-based operation.
- Document command-line arguments and expected outputs.
- Avoid unnecessary time limits on interactive operations.

Machine-readable diagnostic output should be considered where it improves compatibility with external tooling.

## 10. Manufacturer extensions

Manufacturers extending `.lightly Haiku` should be encouraged to:

- Follow the accessibility requirements relevant to their interfaces.
- Preserve accessibility information when extending existing interfaces.
- Avoid introducing inaccessible mandatory configuration steps.
- Document known accessibility limitations.
- Test their extensions with appropriate assistive technologies.

The project may establish additional accessibility requirements for certified or officially supported integrations in the future.

## 11. Testing and verification

Accessibility should be evaluated throughout development.

Potential verification methods include:

- Keyboard-only navigation tests.
- Contrast analysis.
- Screen-reader testing.
- Text scaling tests.
- Automated accessibility checks.
- Manual usability testing.
- Testing with users who rely on assistive technologies.

Automated checks are useful but do not replace manual testing.

## 12. Known limitations

This policy describes development objectives. It does not establish that every feature is currently accessible or WCAG-compliant.

Hardware limitations, firmware constraints, display capabilities and third-party software may affect accessibility.

Known limitations should be documented rather than concealed.

## 13. Reporting accessibility issues

Accessibility issues should be reported through the project's issue-tracking system.

Reports should include:

- The affected component or interface.
- The steps required to reproduce the issue.
- Expected behaviour.
- Actual behaviour.
- Relevant hardware, firmware or software versions.
- Assistive technology used, if applicable.

Avoid including personal medical information or other sensitive information in public reports.

## 14. Continuous improvement

Accessibility requirements should be reviewed as the platform evolves.

The project may expand this policy as firmware, hardware interfaces, graphical environments and manufacturer integrations mature.

Accessibility improvements should be considered during design, implementation, testing and release review.

---

**End of document.**