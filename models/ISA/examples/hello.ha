
; HA64 hello example
; Version 0.2
;
; Demonstrates basic integer execution.
; This is an assembly example, not a complete executable.

.section .text
.global _start

_start:

    ; Load two constants
    ADDI X10, X0, 20
    ADDI X11, X0, 22

    ; Perform addition
    ADD X12, X10, X11

    ; Store result
    ST64 X12, [X2 + 0]

    ; End execution
    EBREAK
