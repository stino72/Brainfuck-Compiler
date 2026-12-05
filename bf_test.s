.text
.global _start

_start:
	leaq	buf(%rip), %rsi

	addb	$'\n', (%rsi)
	mov		$1, %rax
	mov		$1, %rdi
	mov		$1, %rdx
	syscall

	mov		$60, %rax
	mov		$0, %rdi
	syscall

.bss
	.lcomm buf, 2048
