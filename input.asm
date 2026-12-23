section .data
cnt1 db 0x00
cnt2 db 0x00
ans1 db 0x01
ans2 db 0x00
input db 0x05

section .text
    mov a, [input]
    or b, a
    mov b, 0x01
    jz _end
    jmp _jump

_loop1:
    mov [cnt1], a
    mov b, [ans1]
    mov [ans2], b

_loop2:
    mov [cnt2], a
    mov a, [ans1]
    mov b, [ans2]
    add a, b
    mov [ans1], a
    mov a, [cnt2]
    mov b, 0x01
    sub a, b
    jnz _loop2
    mov a, [cnt1]

_jump:
    sub a, b
    jnz _loop1
    mov b, [ans1]

_end:
    mov [0xFF], b
    exit
