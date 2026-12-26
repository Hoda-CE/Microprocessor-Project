
.686
.xmm                                
.model flat, c

MEM_COUNT EQU 16777216              ; 16M dwords = 64 MB
RUNS      EQU 5

.data?
largeArray DWORD MEM_COUNT DUP(?)  

.code


chase PROC PRIVATE
    lfence
    rdtsc                           
    mov  edi, eax
    mov  ebx, edx
    mov  esi, OFFSET largeArray
    mov  ecx, MEM_COUNT
    lfence
chase_loop:
    mov  esi, [esi]                
    dec  ecx
    jnz  chase_loop
    lfence
    rdtsc                           
    sub  eax, edi
    sbb  edx, ebx
    ret
chase ENDP


measure PROC PRIVATE
    push ebx
    push esi
    push edi
    push ebp
    call chase                      
    push 0FFFFFFFFh                 
    push 0FFFFFFFFh                 
    mov  ebp, RUNS
run_loop:
    call chase
    cmp  edx, [esp+4]
    ja   not_better
    jb   better
    cmp  eax, [esp]
    jae  not_better
better:
    mov  [esp], eax
    mov  [esp+4], edx
not_better:
    dec  ebp
    jnz  run_loop
    pop  eax
    pop  edx
    pop  ebp
    pop  edi
    pop  esi
    pop  ebx
    ret
measure ENDP


seq_access_test PROC
    xor  ecx, ecx
build_seq:
    lea  edx, largeArray[ecx*4+4]
    mov  largeArray[ecx*4], edx
    inc  ecx
    cmp  ecx, MEM_COUNT
    jb   build_seq
    mov  largeArray[(MEM_COUNT-1)*4], OFFSET largeArray  
    call measure
    ret
seq_access_test ENDP


rand_access_test PROC
    push ebx
    push esi

    xor  ecx, ecx
init_index:
    mov  largeArray[ecx*4], ecx
    inc  ecx
    cmp  ecx, MEM_COUNT
    jb   init_index

    mov  ebx, 2463534242            
    mov  ecx, MEM_COUNT-1           
shuffle:
    mov  eax, ebx
    shl  eax, 13
    xor  ebx, eax
    mov  eax, ebx
    shr  eax, 17
    xor  ebx, eax
    mov  eax, ebx
    shl  eax, 5
    xor  ebx, eax
    mov  eax, ebx
    xor  edx, edx
    div  ecx                        
    mov  eax, largeArray[ecx*4]     
    mov  esi, largeArray[edx*4]
    mov  largeArray[ecx*4], esi
    mov  largeArray[edx*4], eax
    dec  ecx
    jnz  shuffle

    xor  ecx, ecx
to_address:                        
    mov  eax, largeArray[ecx*4]
    lea  eax, largeArray[eax*4]
    mov  largeArray[ecx*4], eax
    inc  ecx
    cmp  ecx, MEM_COUNT
    jb   to_address

    pop  esi
    pop  ebx
    call measure
    ret
rand_access_test ENDP

END