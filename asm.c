#include "brainfuck.h"
#include <stdio.h>

void mov(FILE* out, int v, char* loc)
{
	if (v == 0) {
		fprintf(out, "\txor     %s, %s\n", loc, loc);
		return;
	}

	fprintf(out, "\tmov     $%d, %s\n", v, loc);
}

void io(FILE* out, int fd, int sys, int* last, int repeat)
{
	if (sys != *last) {
		mov(out, sys, "%rax");
		mov(out, fd, "%rdi");
		*last = sys;
	}
	for (int i = 0; i < repeat; i++) {
		fprintf(out, "\tsyscall\n");
	}
}

void inc(FILE* out, int amount, char suffix, char* loc)
{
	if (amount == 0) return;

	if (amount == 1) {
		fprintf(out, "\tinc%c    %s\n", suffix, loc);
		return;
	}
	if (amount == -1) {
		fprintf(out, "\tdec%c    %s\n", suffix, loc);
		return;
	}
	fprintf(out, "\tadd%c    $%d, %s\n", suffix, amount, loc);
}

int generate_asm(lexer_tokens tokens, int buf_size)
{
	FILE* out = fopen("bf.s", "w+");
	if (out == NULL) return 0;

	fprintf(out, ".text\n.global _start\n\n_start:\n");
	fprintf(out, "\tleaq    buf(%%rip), %%rsi\n");
	fprintf(out, "\tmov     $1, %%rdx\n\n");

	int last_sys = -1;

	for (int i = 0; i < tokens.lenght; i++) {
		int v = tokens.tokens[i].value;

		switch (tokens.tokens[i].op) {
			case OP_INC:
				inc(out, v, 'b', "(%rsi)");
				break;
			case OP_PTR:
				inc(out, v, ' ', "%rsi");
				break;
			case OP_OUT:
				io(out, 1, 1, &last_sys, v);
				break;
			case OP_IN:
				io(out, 0, 0, &last_sys, v);
				break;
			case OP_JZ:
				fprintf(out, "\tcmpb    $0, (%%rsi)\n");
				fprintf(out, "\tjz      L%d\n", v);
				fprintf(out, "L%d:\n", i);
				break;
			case OP_JNZ:
				fprintf(out, "\tcmpb    $0, (%%rsi)\n");
				fprintf(out, "\tjnz     L%d\n", v);
				fprintf(out, "L%d:\n", i);
				break;
			default:
				printf("ERROR: none instruction");
				break;
		}
	}

	fprintf(out, "\tmov     $60, %%rax\n");
	fprintf(out, "\txor     %%rdi, %%rdi\n");
	fprintf(out, "\tsyscall\n\n");
	fprintf(out, ".bss\n\t.lcomm buf, %d\n", buf_size);

	fflush(out);

	fclose(out);

	return 1;
}
