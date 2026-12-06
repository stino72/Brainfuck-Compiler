#ifndef BRAINFUCK_H
#define BRAINFUCK_H

typedef enum
{
	OP_NONE,
	OP_INC,
	OP_PTR,
	OP_OUT,
	OP_IN,
	OP_JZ,
	OP_JNZ,
} operation;

typedef struct
{
	operation op;
	int value;
	int pos;
} token;

typedef struct
{
	token* tokens;
	int lenght;
	int max;
} lexer_tokens;

typedef struct
{
	token* token;
	int addr;
} stack_element;

typedef struct
{
	stack_element* elements;
	int lenght;
	int max;
} stack;

typedef struct
{
	char* bytes;
	int lenght;
	int max;
} elf_bytes;

lexer_tokens lexer(char* bf);
int generate_asm(lexer_tokens tokens, long buf_size, char* name);
int generate_elf(lexer_tokens tokens, long buf_size, char* name);
int interpret(lexer_tokens tokens, long buf_size);

stack_element* stack_pop(stack* s);
void stack_push(stack* s, stack_element elem);

#endif
