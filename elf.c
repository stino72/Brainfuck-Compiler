#include "brainfuck.h"
#include <fcntl.h>
#include <unistd.h>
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

int generate_elf(lexer_tokens tokens, int buf_size)
{
	(void)tokens;
	(void)buf_size;

	int fd = open("bf", O_WRONLY | O_TRUNC | O_CREAT);
	if (fd == -1) return 0;

	// ELF header 0x0 0
	write(fd, "\x7F""ELF\x02\x01\x01\0", 8); // EI_CLASS + EI_DATA + EI_VERSION + EI_OSABI
	write(fd, "\0\0\0\0\0\0\0\0", 8);        // EI_ABIVERSION + EI_PAD
	write(fd, "\x02\0\x3E\0\x01\0\0\0", 8);  // e_type + e_machine + e_version
	write(fd, "\x78\0\x40\0\0\0\0\0", 8);    // e_entry
	write(fd, "\x40\0\0\0\0\0\0\0", 8);      // e_phoff
	write(fd, "\0\0\0\0\0\0\0\0", 8);        // e_shoff
	write(fd, "\0\0\0\0\x40\0\x38\0", 8);    // e_flags + e_ehsize + e_phentsize
	write(fd, "\x01\0\x40\0\0\0\0\0", 8);    // e_phnum + e_shentsize + e_shnum + e_shstrndx

	// Program header 0x40 64
	write(fd, "\x01\0\0\0\x05\0\0\0", 8);    // p_type + p_flags
	write(fd, "\x78\0\0\0\0\0\0\0", 8);      // p_offset
	write(fd, "\x78\0\x40\0\0\0\0\0", 8);    // p_vaddr
	write(fd, "\0\0\0\0\0\0\0\0", 8);        // p_paddr
	write(fd, "\x0C\0\0\0\0\0\0\0", 8);      // p_filesz
	write(fd, "\x0C\0\0\0\0\0\0\0", 8);      // p_memsz
	write(fd, "\0\x10\0\0\0\0\0\0", 8);      // p_align

	// entry point 0x78 120
	write(fd, "\x48\xC7\xC0\x3C\0\0\0", 7);  // mov $60, %rax
	write(fd, "\x48\x31\xFF", 3);            // xor %rdi, %di
	write(fd, "\x0F\x05", 2);                // syscall

	return 0;

	// fprintf(out, ".text\n.global _start\n\n_start:\n");
	// fprintf(out, "\tleaq    buf(%%rip), %%rsi\n");
	// fprintf(out, "\tmov     $1, %%rdx\n\n");
	//
	// int last_sys = -1;
	//
	// for (int i = 0; i < tokens.lenght; i++) {
	// 	int v = tokens.tokens[i].value;
	//
	// 	switch (tokens.tokens[i].op) {
	// 		case OP_INC:
	// 			inc(out, v, 'b', "(%rsi)");
	// 			break;
	// 		case OP_PTR:
	// 			inc(out, v, ' ', "%rsi");
	// 			break;
	// 		case OP_OUT:
	// 			io(out, 1, 1, &last_sys, v);
	// 			break;
	// 		case OP_IN:
	// 			io(out, 0, 0, &last_sys, v);
	// 			break;
	// 		case OP_JZ:
	// 			fprintf(out, "\tcmpb    $0, (%%rsi)\n");
	// 			fprintf(out, "\tjz      L%d\n", v);
	// 			fprintf(out, "L%d:\n", i);
	// 			break;
	// 		case OP_JNZ:
	// 			fprintf(out, "\tcmpb    $0, (%%rsi)\n");
	// 			fprintf(out, "\tjnz     L%d\n", v);
	// 			fprintf(out, "L%d:\n", i);
	// 			break;
	// 		default:
	// 			printf("ERROR: none instruction");
	// 			break;
	// 	}
	// }
	//
	// fprintf(out, "\tmov     $60, %%rax\n");
	// fprintf(out, "\txor     %%rdi, %%rdi\n");
	// fprintf(out, "\tsyscall\n\n");
	// fprintf(out, ".bss\n\t.lcomm buf, %d\n", buf_size);
	//
	// fflush(out);
	//
	// fclose(out);
	//
	// return 1;
}
