
; HA64 parallel compute example
; Version 0.2
;
; Each work-item squares one array element.
;
; X10 = input buffer base
; X11 = output buffer base

.section .compute
.global compute_square

compute_square:

    ; Obtain work-item identifier
    GID X1

    ; Calculate element offset
    SHLI X2, X1, 2

    ; Calculate input address
    ADD X3, X10, X2

    ; Load input
    LD32 X4, [X3]

    ; Square element
    MUL X5, X4, X4

    ; Calculate output address
    ADD X6, X11, X2

    ; Store result
    ST32 X5, [X6]

    RET
