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
	write(fd, "\x7F" "ELF"    "\x02\x01\x01\x00", 8); // EI_CLASS + EI_DATA + EI_VERSION + EI_OSABI
	write(fd, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // EI_ABIVERSION + EI_PAD
	write(fd, "\x02\x00\x3E\x00\x01\x00\x00\x00", 8); // e_type + e_machine + e_version
	write(fd, "\xF0\x00\x40\x00\x00\x00\x00\x00", 8); // e_entry
	write(fd, "\x40\x00\x00\x00\x00\x00\x00\x00", 8); // e_phoff
	write(fd, "\xB0\x00\x00\x00\x00\x00\x00\x00", 8); // e_shoff
	write(fd, "\x00\x00\x00\x00\x40\x00\x38\x00", 8); // e_flags + e_ehsize + e_phentsize
	write(fd, "\x02\x00\x40\x00\x01\x00\x00\x00", 8); // e_phnum + e_shentsize + e_shnum + e_shstrndx

	// Program header (.text) 0x40 64
	write(fd, "\x01\x00\x00\x00\x05\x00\x00\x00", 8); // p_type + p_flags
	write(fd, "\xF0\x00\x00\x00\x00\x00\x00\x00", 8); // p_offset
	write(fd, "\xF0\x00\x40\x00\x00\x00\x00\x00", 8); // p_vaddr
	write(fd, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // p_paddr
	write(fd, "\x29\x00\x00\x00\x00\x00\x00\x00", 8); // p_filesz
	write(fd, "\x29\x00\x00\x00\x00\x00\x00\x00", 8); // p_memsz
	write(fd, "\x00\x10\x00\x00\x00\x00\x00\x00", 8); // p_align

	// Program header (.bss) 0x78 120
	write(fd, "\x01\x00\x00\x00\x03\x00\x00\x00", 8); // p_type + p_flags
	write(fd, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // p_offset
	write(fd, "\x00\x00\x80\x00\x00\x00\x00\x00", 8); // p_vaddr
	write(fd, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // p_paddr
	write(fd, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // p_filesz
	write(fd, "\x00\x08\x00\x00\x00\x00\x00\x00", 8); // p_memsz
	write(fd, "\x00\x10\x00\x00\x00\x00\x00\x00", 8); // p_align

	// Section header (.bss) 0xB0 176
	write(fd, "\x00\x00\x00\x00\x08\x00\x00\x00", 8); // sh_name + sh_type
	write(fd, "\x03\x00\x00\x00\x00\x00\x00\x00", 8); // sh_flags
	write(fd, "\x00\x00\x80\x00\x00\x00\x00\x00", 8); // sh_addr
	write(fd, "\x00\x00\x80\x00\x00\x00\x00\x00", 8); // sh_offset
	write(fd, "\x00\x08\x00\x00\x00\x00\x00\x00", 8); // sh_size
	write(fd, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // sh_link + sh_info
	write(fd, "\x04\x00\x00\x00\x00\x00\x00\x00", 8); // sh_addralign
	write(fd, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // sh_entsize

	// entry point 0xF0 240
	write(fd, "\x48\x8D\x35\xF9\xFF\x3F\x00", 7);     // leaq buf(%rip), %rsi
	write(fd, "\x80\x06\n", 3);                       // addb $10, (%rsi)
	write(fd, "\x48\xC7\xC0\x01\x00\x00\x00", 7);     // mov $1, %rax
	write(fd, "\x48\xC7\xC7\x01\x00\x00\x00", 7);     // mov $1, %rdi
	write(fd, "\x48\xC7\xC2\x01\x00\x00\x00", 7);     // mov $1, %rdx
	write(fd, "\x0F\x05", 2);                         // syscall

	write(fd, "\x48\xC7\xC0\x3C\x00\x00\x00", 7);     // mov $60, %rax
	write(fd, "\x48\x31\xFF", 3);                     // xor %rdi, %rdi
	write(fd, "\x0F\x05", 2);                         // syscall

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
