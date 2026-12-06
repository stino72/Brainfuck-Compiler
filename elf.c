#include "brainfuck.h"
#include <asm-generic/errno-base.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>

#define BYTE_COUNT 1024

#define RTR 0b11000000
#define PTR 0b00000000

#define RAX 0b00000000
#define RDX 0b00000010
#define RSI 0b00000110
#define RDI 0b00000111

#define INC 0b00000000
#define DEC 0b00000001

#define syscall(elf) append_bytes(elf, "\x0F\x05", 2);

int append_bytes(elf_bytes* elf, char* b, int amount)
{
	if (elf->lenght + amount > elf->max) {
		elf->max += BYTE_COUNT;
		elf->bytes = realloc(elf->bytes, elf->max);
		if (elf->bytes == NULL) exit(1);
	}

	memcpy(&elf->bytes[elf->lenght], b, amount);
	elf->lenght += amount;

	return amount;
}

int append_byte(elf_bytes* elf, char b)
{
	if (elf->lenght >= elf->max) {
		elf->max += BYTE_COUNT;
		elf->bytes = realloc(elf->bytes, elf->max);
		if (elf->bytes == NULL) exit(1);
	}

	elf->bytes[elf->lenght] = b;
	elf->lenght++;

	return 1;
}

char get_loc(char mod, char reg, char rm)
{
	return mod | (reg << 3) | rm;
}

void int_to_bytes(char out[4], unsigned int v)
{
	for (int i = 0; i < 4; i++) {
		out[i] = (unsigned char)((v >> (8 * i)) & 0xFF);
	}
}

void long_to_bytes(char out[8], unsigned long v)
{
	for (int i = 0; i < 8; i++) {
		out[i] = (unsigned char)((v >> (8 * i)) & 0xFF);
	}
}

int mov(elf_bytes* elf, int v, char mod, char loc)
{
	int len = 0;

	if (v == 0) {
		len += append_bytes(elf, "\x48\x31", 2); // xor
		len += append_byte(elf, get_loc(mod, loc, loc));
		return len;
	}

	char value[4];
	int_to_bytes(value, v);

	len += append_bytes(elf, "\x48\xC7", 2);     // mov
	len += append_byte(elf, get_loc(mod, 0, loc));
	len += append_bytes(elf, value, 4);

	return len;
}

int io(elf_bytes* elf, int fd, int sys, int* last, int repeat)
{
	int len = 0;

	if (sys != *last) {
		len += mov(elf, sys, RTR, RAX);
		len += mov(elf, fd, RTR, RDI);
		*last = sys;
	}
	for (int i = 0; i < repeat; i++) {
		len += syscall(elf)
	}

	return len;
}

int inc(elf_bytes* elf, int amount, char mod, char loc)
{
	if (amount == 0) return 0;

	int len = 0;

	if (amount == 1) {
		len += append_bytes(elf, "\x48\xFF", 2);
		len += append_byte(elf, get_loc(mod, INC, loc));
		return len;
	}
	if (amount == -1) {
		len += append_bytes(elf, "\x48\xFF", 2);
		len += append_byte(elf, get_loc(mod, DEC, loc));
		return len;
	}

	if (amount >= -128 && amount <= 127) {
		len += append_bytes(elf, "\x48\x83", 2);
		len += append_byte(elf, get_loc(mod, 0, loc));
		len += append_byte(elf, amount);
		return len;
	}

	char bytes[4];
	int_to_bytes(bytes, amount);

	len += append_bytes(elf, "\x48\x81", 2);
	len += append_byte(elf, get_loc(mod, 0, loc));

	len += append_bytes(elf, bytes, 4);

	return len;
}

int incb(elf_bytes* elf, char amount, char mod, char loc)
{
	if (amount == 0) return 0;

	int len = 0;

	if (amount == 1) {
		len += append_byte(elf, '\xFE');
		len += append_byte(elf, get_loc(mod, INC, loc));
		return len;
	}
	if (amount == -1) {
		len += append_byte(elf, '\xFE');
		len += append_byte(elf, get_loc(mod, DEC, loc));
		return len;
	}
	len += append_byte(elf, '\x80');
	len += append_byte(elf, get_loc(mod, 0, loc));
	len += append_byte(elf, amount);

	return len;
}

int generate_elf(lexer_tokens tokens, long buf_size, char* name)
{
	int fd = open(name, O_WRONLY | O_TRUNC | O_CREAT, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH);
	if (fd == -1) return 1;

	elf_bytes elf = {malloc(BYTE_COUNT), 0, BYTE_COUNT};
	if (elf.bytes == NULL) return 1;

	char buf[8];
	long_to_bytes(buf, buf_size);

	// ELF header 0x0 0
	append_bytes(&elf, "\x7F" "ELF"    "\x02\x01\x01\x00", 8); // EI_CLASS + EI_DATA + EI_VERSION + EI_OSABI
	append_bytes(&elf, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // EI_ABIVERSION + EI_PAD
	append_bytes(&elf, "\x02\x00\x3E\x00\x01\x00\x00\x00", 8); // e_type + e_machine + e_version
	append_bytes(&elf, "\xF0\x00\x40\x00\x00\x00\x00\x00", 8); // e_entry
	append_bytes(&elf, "\x40\x00\x00\x00\x00\x00\x00\x00", 8); // e_phoff
	append_bytes(&elf, "\xB0\x00\x00\x00\x00\x00\x00\x00", 8); // e_shoff
	append_bytes(&elf, "\x00\x00\x00\x00\x40\x00\x38\x00", 8); // e_flags + e_ehsize + e_phentsize
	append_bytes(&elf, "\x02\x00\x40\x00\x01\x00\x00\x00", 8); // e_phnum + e_shentsize + e_shnum + e_shstrndx

	// Program header (.text) 0x40 64
	append_bytes(&elf, "\x01\x00\x00\x00\x05\x00\x00\x00", 8); // p_type + p_flags
	append_bytes(&elf, "\xF0\x00\x00\x00\x00\x00\x00\x00", 8); // p_offset
	append_bytes(&elf, "\xF0\x00\x40\x00\x00\x00\x00\x00", 8); // p_vaddr
	append_bytes(&elf, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // p_paddr
	append_bytes(&elf, "\x00\xFF\x00\x00\x00\x00\x00\x00", 8); // p_filesz
	append_bytes(&elf, "\x00\xFF\x00\x00\x00\x00\x00\x00", 8); // p_memsz
	append_bytes(&elf, "\x00\x10\x00\x00\x00\x00\x00\x00", 8); // p_align

	// Program header (.bss) 0x78 120
	append_bytes(&elf, "\x01\x00\x00\x00\x03\x00\x00\x00", 8); // p_type + p_flags
	append_bytes(&elf, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // p_offset
	append_bytes(&elf, "\x00\x00\x80\x00\x00\x00\x00\x00", 8); // p_vaddr
	append_bytes(&elf, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // p_paddr
	append_bytes(&elf, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // p_filesz
	append_bytes(&elf, buf, 8);                                // p_memsz
	append_bytes(&elf, "\x00\x10\x00\x00\x00\x00\x00\x00", 8); // p_align

	// Section header (.bss) 0xB0 176
	append_bytes(&elf, "\x00\x00\x00\x00\x08\x00\x00\x00", 8); // sh_name + sh_type
	append_bytes(&elf, "\x03\x00\x00\x00\x00\x00\x00\x00", 8); // sh_flags
	append_bytes(&elf, "\x00\x00\x80\x00\x00\x00\x00\x00", 8); // sh_addr
	append_bytes(&elf, "\x00\x00\x80\x00\x00\x00\x00\x00", 8); // sh_offset
	append_bytes(&elf, buf, 8);                                // sh_size
	append_bytes(&elf, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // sh_link + sh_info
	append_bytes(&elf, "\x04\x00\x00\x00\x00\x00\x00\x00", 8); // sh_addralign
	append_bytes(&elf, "\x00\x00\x00\x00\x00\x00\x00\x00", 8); // sh_entsize

	// entry point 0xF0 240
	int len = 0;

	len += append_bytes(&elf, "\x48\x8D\x35\xF9\xFF\x3F\x00", 7);     // leaq buf(%rip), %rsi
	len += mov(&elf, 1, RTR, RDX);

	int last_sys = -1;

	stack s = {malloc(64 * sizeof(stack_element)), 0, 64};
	if (s.elements == NULL) exit(1);

	for (int i = 0; i < tokens.lenght; i++) {
		int v = tokens.tokens[i].value;

		switch (tokens.tokens[i].op) {
			case OP_INC:
				len += incb(&elf, v, PTR, RSI);
				break;
			case OP_PTR:
				len += inc(&elf, v, RTR, RSI);
				break;
			case OP_OUT:
				len += io(&elf, 1, 1, &last_sys, v);
				break;
			case OP_IN:
				len += io(&elf, 0, 0, &last_sys, v);
				break;
			case OP_JZ:
				len += append_bytes(&elf, "\x80\x3E\x00", 3);
				len += append_bytes(&elf, "\x0F\x84\0\0\0\0", 6);
				stack_push(&s, (stack_element){NULL, len});
				last_sys = -1;
				break;
			case OP_JNZ:
				len += append_bytes(&elf, "\x80\x3E\x00", 3);
				len += append_bytes(&elf, "\x0F\x85", 2);
				stack_element elm = *stack_pop(&s);

				char v[4];
				int offset = elm.addr - (len + 4);

				int_to_bytes(v, offset);

				len += append_bytes(&elf, v, 4);

				int_to_bytes(v, -offset);

				memcpy(&elf.bytes[elm.addr - 4 + 240], v, 4);
				last_sys = -1;
				break;
			default:
				printf("ERROR: none instruction");
				break;
		}
	}

	len += mov(&elf, 60, RTR, RAX);
	len += mov(&elf, 0, RTR, RDI);
	len += syscall(&elf);

	long_to_bytes(buf, len);
	memcpy(&elf.bytes[96], buf, 8);
	memcpy(&elf.bytes[104], buf, 8);

	write(fd, elf.bytes, elf.lenght);
	close(fd);

	free(s.elements);
	free(elf.bytes);

	return 0;
}
