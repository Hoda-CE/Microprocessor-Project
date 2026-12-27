.686
.model flat, C

.data
ALIGN 16
memVar DWORD 1

.code

bench_nop_loop PROC USES ebx esi edi, iterations:DWORD
    mov ecx, iterations
    test ecx, ecx
    jz done_zero

    xor eax, eax
    cpuid
    rdtsc
    mov esi, eax
    mov edi, edx

    mov ecx, iterations
    xor eax, eax
    mov ebx, 1

ALIGN 16
nop_loop:
    nop
    dec ecx
    jnz nop_loop

    xor eax, eax
    cpuid
    rdtsc

    sub eax, esi
    sbb edx, edi
    ret

done_zero:
    xor eax, eax
    xor edx, edx
    ret
bench_nop_loop ENDP

bench_add_reg PROC USES ebx esi edi, iterations:DWORD
    mov ecx, iterations
    test ecx, ecx
    jz done_zero

    xor eax, eax
    cpuid
    rdtsc
    mov esi, eax
    mov edi, edx

    mov ecx, iterations
    xor eax, eax
    mov ebx, 1

ALIGN 16
add_reg_loop:
    add eax, ebx
    dec ecx
    jnz add_reg_loop

    xor eax, eax
    cpuid
    rdtsc

    sub eax, esi
    sbb edx, edi
    ret

done_zero:
    xor eax, eax
    xor edx, edx
    ret
bench_add_reg ENDP

bench_add_mem_read PROC USES ebx esi edi, iterations:DWORD
    mov ecx, iterations
    test ecx, ecx
    jz done_zero

    xor eax, eax
    cpuid
    rdtsc
    mov esi, eax
    mov edi, edx

    mov ecx, iterations
    xor eax, eax
    mov ebx, 1

ALIGN 16
add_mem_read_loop:
    add eax, DWORD PTR [memVar]
    dec ecx
    jnz add_mem_read_loop

    xor eax, eax
    cpuid
    rdtsc

    sub eax, esi
    sbb edx, edi
    ret

done_zero:
    xor eax, eax
    xor edx, edx
    ret
bench_add_mem_read ENDP

bench_add_mem_rmw PROC USES ebx esi edi, iterations:DWORD
    mov ecx, iterations
    test ecx, ecx
    jz done_zero

    xor eax, eax
    cpuid
    rdtsc
    mov esi, eax
    mov edi, edx

    mov ecx, iterations
    mov eax, 1
    mov ebx, 1

ALIGN 16
add_mem_rmw_loop:
    add DWORD PTR [memVar], eax
    dec ecx
    jnz add_mem_rmw_loop

    xor eax, eax
    cpuid
    rdtsc

    sub eax, esi
    sbb edx, edi
    ret

done_zero:
    xor eax, eax
    xor edx, edx
    ret
bench_add_mem_rmw ENDP

END
