.686
.model flat, c
includelib kernel32.lib
Sleep PROTO STDCALL :DWORD
.code

get_vendor PROC
    push ebx
    push edi
    mov edi, [esp+12]

    xor eax, eax
    cpuid

    mov [edi],   ebx
    mov [edi+4], edx
    mov [edi+8], ecx
    mov byte ptr [edi+12], 0

    pop edi
    pop ebx
    ret
get_vendor ENDP

get_brand PROC
    push ebx
    push edi
    mov edi, [esp+12]

    mov eax, 80000002h
    cpuid
    mov [edi],    eax
    mov [edi+4],  ebx
    mov [edi+8],  ecx
    mov [edi+12], edx

    mov eax, 80000003h
    cpuid
    mov [edi+16], eax
    mov [edi+20], ebx
    mov [edi+24], ecx
    mov [edi+28], edx

    mov eax, 80000004h
    cpuid
    mov [edi+32], eax
    mov [edi+36], ebx
    mov [edi+40], ecx
    mov [edi+44], edx

    mov byte ptr [edi+48], 0
    pop edi
    pop ebx
    ret
get_brand ENDP

has_tsc PROC
    push ebx
    mov eax, 1
    cpuid
    xor eax, eax        ; 
    test edx, 10h       ; 
    setnz al            ; 
    pop ebx
    ret
has_tsc ENDP

measure_tsc PROC
    rdtsc                   ; 
    push edx                ; 
    push eax                ; 

    push 1000               ; 
    call Sleep              ; 

    rdtsc                   ; 
    pop ecx                 ; 
    sub eax, ecx            ; 
    pop ecx                 ; 
    sbb edx, ecx            ; 
    ret                     ; 
measure_tsc ENDP

END
