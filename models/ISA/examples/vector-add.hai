
; HA64 SIMD vector addition
; Version 0.2
;
; V1 = input array A
; V2 = input array B
; V3 = output array C

.section .text
.global vector_add

vector_add:

    VLOAD.U32 V1, [X10]
    VLOAD.U32 V2, [X11]

    VADD.U32 V3, V1, V2

    VSTORE.U32 V3, [X12]

    RET
