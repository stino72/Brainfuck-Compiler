.text
.global _start

_start:
	leaq    buf(%rip), %rsi
	mov     $1, %rdx

	addb    $8, (%rsi)
	cmpb    $0, (%rsi)
	jz      L29
L1:
	inc     %rsi
	addb    $4, (%rsi)
	cmpb    $0, (%rsi)
	jz      L15
L4:
	inc     %rsi
	addb    $2, (%rsi)
	inc     %rsi
	addb    $3, (%rsi)
	inc     %rsi
	addb    $3, (%rsi)
	inc     %rsi
	incb    (%rsi)
	add     $-4, %rsi
	decb    (%rsi)
	cmpb    $0, (%rsi)
	jnz     L4
L15:
	inc     %rsi
	incb    (%rsi)
	inc     %rsi
	incb    (%rsi)
	inc     %rsi
	decb    (%rsi)
	add     $2, %rsi
	incb    (%rsi)
	cmpb    $0, (%rsi)
	jz      L26
L24:
	dec     %rsi
	cmpb    $0, (%rsi)
	jnz     L24
L26:
	dec     %rsi
	decb    (%rsi)
	cmpb    $0, (%rsi)
	jnz     L1
L29:
	add     $2, %rsi
	mov     $1, %rax
	mov     $1, %rdi
	syscall
	inc     %rsi
	addb    $-3, (%rsi)
	syscall
	addb    $7, (%rsi)
	syscall
	syscall
	addb    $3, (%rsi)
	syscall
	add     $2, %rsi
	syscall
	dec     %rsi
	decb    (%rsi)
	syscall
	dec     %rsi
	syscall
	addb    $3, (%rsi)
	syscall
	addb    $-6, (%rsi)
	syscall
	addb    $-8, (%rsi)
	syscall
	add     $2, %rsi
	incb    (%rsi)
	syscall
	inc     %rsi
	addb    $2, (%rsi)
	syscall
	mov     $60, %rax
	xor     %rdi, %rdi
	syscall

.bss
	.lcomm buf, 2048
