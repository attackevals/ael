WOW64_CS64 EQU 033h
WOW64_CS32 EQU 023h

PUBLIC direct_syscall

.code

; Contract:
;   WOW64 caller:
;       NTSTATUS __stdcall direct_syscall(syscall_ctx* ctx)
;
direct_syscall PROC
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
    ;   [ebp+08h] = ctx
    mov     r11d, dword ptr [r10 + 08h]

    ; Store non-volatile registers altered by rep movsq on the x64 stack
    push    rsi
    push    rdi

    ; Allocate 96 bytes (60h) to frame the stack parameters where a syscall
    ; expects them.
    ;   40 bytes (28h) = Offset where syscall expects parameter 5
    ;   56 bytes (38h) = Maximum 7 call stack parameters from WOW64
    sub     rsp, 60h

    ; Bulk copy stack parameters (>5)
    lea     rsi, [r11 + 28h]      
    lea     rdi, [rsp + 28h]
    mov     ecx, 7                
    rep movsq                     

    ; Load register parameters
    mov     rax, [r11]            ; rax = ctx->rax (SSN)
    mov     r10, [r11 + 08h]      ; r10 = ctx->r10 (Param 1)
    mov     rdx, [r11 + 10h]      ; rdx = ctx->rdx (Param 2)
    mov     r8,  [r11 + 18h]      ; r8  = ctx->r8  (Param 3)
    mov     r9,  [r11 + 20h]      ; r9  = ctx->r9  (Param 4)
    db      0Fh, 005h             ; syscall

    ; Clean up
    add     rsp, 60h
    pop     rdi                   
    pop     rsi
    lea     r11, [wow64_return]

    ; Far return back to WOW64
    push    WOW64_CS32
    push    r11
    db 48h, 0CBh                  ; retfq

wow64_return:
    db 5Dh                        ; pop ebp
    db 0C2h, 04h, 00h             ; ret 4

direct_syscall ENDP
END
