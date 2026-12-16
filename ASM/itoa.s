section .text

extern strlen
extern calc_len
global itoa

itoa:
    push    ebp
    mov        ebp, esp    ; stack frame

    push    ebx
    push    esi
    push    edi

    push    dword [ebp + 20]
    call    strlen            ; base len
    add        esp, 4                ; pop last think without using a register
    push    eax                    ; saves base len
    mov        edi, [ebp + 8]        ; first arg (num)
    mov        esi, [ebp + 12]        ; second arg (char *)
    mov        ecx, [ebp + 16]        ; thirs arg (len)
    mov        ebx, [ebp + 20]        ; fourth arg (base)
    mov        edx, 0
    

    cmp        edi, 0                ; check if the number is + of - 0
    jge        .zero                ; skip the next two lines if greater or equal than 0
    neg        edi
    mov        byte [esi], '-'

    .zero:
    mov        eax, [ebp + 16]
    dec        eax
    mov        byte [esi + eax], 0
    dec        eax
    mov        [ebp + 16], eax
    
    .loop:
    cmp     edi, [ebp - 16]
    jl      .end
    mov     eax, edi            ; divide edi
    xor     edx, edx            ; edx = 0, but more optimized
    div     dword [ebp - 16]        ; divide by the len
    mov     edi, eax            ; updates the number
    movzx    edx, byte [ebx + edx]
    mov        eax, dword [ebp + 16]
    mov     byte [esi + eax], dl
    sub        dword [ebp + 16], 1
    jmp        .loop                ; jumps back to the loop

    .end:
    mov        eax, [ebp + 16]
    movzx    edx, byte [ebx + edi]
    mov     byte [esi + eax], dl
    sub        dword [ebp + 16], 1

    mov        eax, [ebp + 16]
    inc        eax
    lea        eax, [esi + eax]    ; valeur de retour : buffer
    add        esp, 4             ; retire la longueur sauvegardée
    pop        edi
    pop        esi
    pop        ebx
    pop        ebp
    ret

