.text
.global _start

_start:
	leaq    buf(%rip), %rsi

	addb    $8, (%rsi)
	cmpb    $0, (%rsi)
	jz      L29
L1:
	add     $1, %rsi
	addb    $4, (%rsi)
	cmpb    $0, (%rsi)
	jz      L15
L4:
	add     $1, %rsi
	addb    $2, (%rsi)
	add     $1, %rsi
	addb    $3, (%rsi)
	add     $1, %rsi
	addb    $3, (%rsi)
	add     $1, %rsi
	addb    $1, (%rsi)
	add     $-4, %rsi
	addb    $-1, (%rsi)
	cmpb    $0, (%rsi)
	jnz     L4
L15:
	add     $1, %rsi
	addb    $1, (%rsi)
	add     $1, %rsi
	addb    $1, (%rsi)
	add     $1, %rsi
	addb    $-1, (%rsi)
	add     $2, %rsi
	addb    $1, (%rsi)
	cmpb    $0, (%rsi)
	jz      L26
L24:
	add     $-1, %rsi
	cmpb    $0, (%rsi)
	jnz     L24
L26:
	add     $-1, %rsi
	addb    $-1, (%rsi)
	cmpb    $0, (%rsi)
	jnz     L1
L29:
	add     $2, %rsi
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	add     $1, %rsi
	addb    $-3, (%rsi)
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	addb    $7, (%rsi)
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	addb    $3, (%rsi)
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	add     $2, %rsi
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	add     $-1, %rsi
	addb    $-1, (%rsi)
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	add     $-1, %rsi
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	addb    $3, (%rsi)
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	addb    $-6, (%rsi)
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	addb    $-8, (%rsi)
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	add     $2, %rsi
	addb    $1, (%rsi)
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	add     $1, %rsi
	addb    $2, (%rsi)
	mov     $1, %rax
	mov     $1, %rdi
	mov     $1, %rdx
	syscall
	mov     $60, %rax
	mov     $0, %rdi
	syscall

.bss
	.lcomm buf, 2048
