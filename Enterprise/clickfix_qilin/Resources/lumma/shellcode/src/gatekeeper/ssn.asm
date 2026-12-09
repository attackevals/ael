WOW64_CS64 EQU 033h
WOW64_CS32 EQU 023h

EXTERN entry:PROC
PUBLIC gate

.code

; Contract:
;   WOW64 caller:
;       error __cdecl gate(ssn_entry* entries, uint32_t* count)
;
gate PROC
    ; Raw x86 opcodes for x64 assembler
    db 55h                        ; push ebp
    db 8Bh, 0ECh                  ; mov  ebp, esp
    db 0E8h, 00h, 00h, 00h, 00h   ; call anchor_pc

anchor_pc:
    db 58h                        ; pop eax to get current address
    db 05h                        ; add eax, imm32
    dd long_mode - anchor_pc

    ; Far return into the 64-bit WOW64 user code segment.
    db 6Ah, WOW64_CS64            ; push 33h
    db 50h                        ; push eax
    db 0CBh                       ; retf

long_mode:
    ; Ensure esp doesn't have garbage in upper bits
    mov     esp, esp
    
    ; Preserve a zero-extended pointer to the x86 frame.
    mov     r10d, ebp

    ; x86 frame:
    ;   [ebp+00h] = saved EBP
    ;   [ebp+04h] = return address
    ;   [ebp+08h] = entries
    ;   [ebp+0Ch] = count
    mov     ecx, dword ptr [r10 + 08h]
    mov     edx, dword ptr [r10 + 0Ch]

    push    rbp
    mov     rbp, rsp
    and     rsp, -16              ; align rsp
    sub     rsp, 20h              ; shadow space
    call    entry

    lea     r11, [wow64_return]
    mov     rsp, rbp
    pop     rbp

    ; Far return back to WOW64.
    push    WOW64_CS32
    push    r11
    db 48h, 0CBh                  ; retfq

wow64_return:
    db 5Dh                        ; pop ebp
    db 0C3h                       ; ret

gate ENDP
END