section .data
    denominator dq 255.0

section .text
bits 64
default rel

global imgCvtGrayIntToDouble

imgCvtGrayIntToDouble:
    MOV EAX, ECX    ; zeroes upper 32 bits of RAX
    MOV R11D, EDX   ; zeroes upper 32 bits of R11
    IMUL RAX, R11   ; clean 64-bit pixel count

    XOR   R10, R10              ; R10 = index i = 0
    MOVSD XMM0, [denominator]   ; Sets the denominator of 255

convert:
    XOR R11, R11
    MOV R11B, BYTE [R8 + R10]    ; Load 8-bit unsigned int (uint8) 
    CVTSI2SD XMM1, R11           ; Convert int to double
    DIVSD XMM1, XMM0             ; Divide by 255.0
    MOVSD [R9 + R10*8], XMM1     ; Store double into outputImage[i]
    INC R10
    CMP R10, RAX
    JL convert

    ret