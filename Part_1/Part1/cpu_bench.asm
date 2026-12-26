.686
.model flat, C

.code

; =============================================================================
; uint64_t bench_nop_loop(uint32_t iterations)
; Measures total clock cycles of the baseline NOP loop
; =============================================================================
bench_nop_loop PROC USES ebx esi edi, iterations:DWORD
    mov ecx, iterations
    test ecx, ecx
    jz done_zero

    ; 1. Serialize pipeline and read start timestamp (T1)
    xor eax, eax
    cpuid
    rdtsc
    mov esi, eax            ; Save low 32 bits of T1
    mov edi, edx            ; Save high 32 bits of T1

    ; 2. Prepare loop registers (matched with Day 2 loops)
    mov ecx, iterations
    xor eax, eax
    mov ebx, 1

ALIGN 16
nop_loop:
    nop
    dec ecx
    jnz nop_loop

    ; 3. Serialize pipeline and read end timestamp (T2)
    xor eax, eax
    cpuid
    rdtsc

    ; 4. 64-bit subtraction (T2 - T1) in EDX:EAX
    sub eax, esi
    sbb edx, edi
    ret

done_zero:
    xor eax, eax
    xor edx, edx
    ret
bench_nop_loop ENDP

END
