.syntax unified
    .cpu cortex-m7
    .thumb

    .global calculate
    .type calculate, %function

calculate:
    PUSH {R4, R5}
    MOV R3, #10
    MOV R4, #0
.loop:
    CMP R0, #0
    BLE .end  
    ADD R5, R1, R2
    ADD R4, R5
    MLA R4, R1, R2, R4
    CMP R5, R3 
    ITE   LT
    MOVLT R1, R5
    MOVGE R1, R3 
    SUB R0, #1
    B .loop

.end:
    MOV R0, R4
    POP {R4, R5}
    bx lr