// Lab1EX3_1.s exactly as submitted (kept for the CI regression check).
.global main
.extern printf

main:
    MOV     R3, #30
    MOV     R4, #40
    ADD     R3, R3, R4
    MOV     R1, R3
    LDR     R0, =string
    BL      printf
    B       exit

exit:
    MOV     R7, #1
    SVC     0

.data
string:
    .asciz "%d\n"
