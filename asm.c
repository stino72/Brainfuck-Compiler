#include "brainfuck.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void mov_asm(FILE* out, int v, char* loc)
{
	if (v == 0) {
		fprintf(out, "\txor     %s, %s\n", loc, loc);
		return;
	}

	fprintf(out, "\tmov     $%d, %s\n", v, loc);
}

void io_asm(FILE* out, int fd, int sys, int* last, int repeat)
{
	if (sys != *last) {
		mov_asm(out, sys, "%rax");
		mov_asm(out, fd, "%rdi");
		*last = sys;
	}
	for (int i = 0; i < repeat; i++) {
		fprintf(out, "\tsyscall\n");
	}
}

void inc_asm(FILE* out, int amount, char suffix, char* loc)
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

int generate_asm(lexer_tokens tokens, long buf_size, char* name)
{
	int len = strlen(name) + 3;
	char* actual_name = malloc(len * sizeof(char));
	if (actual_name == NULL) return 1;

	snprintf(actual_name, len, "%s.s", name);

	FILE* out = fopen(actual_name, "w+");
	free(actual_name);
	if (out == NULL) return 1;

	fprintf(out, ".text\n.global _start\n\n_start:\n");
	fprintf(out, "\tleaq    buf(%%rip), %%rsi\n");
	fprintf(out, "\tmov     $1, %%rdx\n\n");

	int last_sys = -1;

	for (int i = 0; i < tokens.lenght; i++) {
		int v = tokens.tokens[i].value;

		switch (tokens.tokens[i].op) {
			case OP_INC:
				inc_asm(out, v, 'b', "(%rsi)");
				break;
			case OP_PTR:
				inc_asm(out, v, ' ', "%rsi");
				break;
			case OP_OUT:
				io_asm(out, 1, 1, &last_sys, v);
				break;
			case OP_IN:
				io_asm(out, 0, 0, &last_sys, v);
				break;
			case OP_JZ:
				fprintf(out, "\tcmpb    $0, (%%rsi)\n");
				fprintf(out, "\tjz      L%d\n", v);
				fprintf(out, "L%d:\n", i);
				last_sys = -1;
				break;
			case OP_JNZ:
				fprintf(out, "\tcmpb    $0, (%%rsi)\n");
				fprintf(out, "\tjnz     L%d\n", v);
				fprintf(out, "L%d:\n", i);
				last_sys = -1;
				break;
			default:
				printf("ERROR: none instruction");
				break;
		}
	}

	fprintf(out, "\tmov     $60, %%rax\n");
	fprintf(out, "\txor     %%rdi, %%rdi\n");
	fprintf(out, "\tsyscall\n\n");
	fprintf(out, ".bss\n\t.lcomm buf, %zu\n", buf_size);

	fflush(out);

	fclose(out);

	return 0;
}
