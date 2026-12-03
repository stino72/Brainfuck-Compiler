.text
.global _start

_start:
	leaq	buf(%rip), %rsi
	movb	$'a', (%rsi)

	incb	(%rsi)
	inc		%rsi
	mov		$0, %rax
	mov		$0, %rdi
	mov		$1, %rdx
	syscall

	addb	$255, (%rsi)

	inc		%rsi
	movb	$'\n', (%rsi)

	add		$-2, %rsi

	mov		$1, %rax
	mov		$1, %rdi
	mov		$3, %rdx
	syscall

L1:
	cmpb	$0, (%rsi)
	jnz		L1

	mov		$60, %rax
	mov		$0, %rdi
	syscall

.bss
	.lcomm buf, 2048
