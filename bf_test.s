.text
.global _start

_start:
	leaq	buf(%rip), %rsi

	addb	$'\n', (%rsi)
	mov		$1, %rax
	mov		$1, %rdi
	mov		$1, %rdx
	syscall

	inc		%rsi
	inc		%rdx
	dec		%rsi
	add		$2, %rsi
	add		$111111111, %rsi

	incb	(%rsi)
	decb	(%rsi)
	addb	$2, (%rsi)

	mov		$60, %rax
	mov		$0, %rdi
	syscall

.bss
	.lcomm buf, 2048
