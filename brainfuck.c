#include "brainfuck.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>



int main(int argc, char** argv)
{
	if (argc < 2) return 1;

	char* bf = argv[1];

	for (int i = 0; bf[i] != '\0'; i++) {
		if (isspace(bf[i])) bf[i] = ' ';
	}

	lexer_tokens tokens = lexer(bf);

	// for (int i = 0; i < tokens.lenght; i++) {
	// 	int v = tokens.tokens[i].value;
	// 	printf("pos: %d ", tokens.tokens[i].pos);
	//
	// 	switch (tokens.tokens[i].op) {
	// 		case OP_INC:
	// 			printf("op: OP_INC (+/-) value: %d\n", v);
	// 			break;
	// 		case OP_PTR:
	// 			printf("op: OP_PTR (</>) value: %d\n", v);
	// 			break;
	// 		case OP_OUT:
	// 			printf("op: OP_OUT (.)   repeat: %d\n", v);
	// 			break;
	// 		case OP_IN:
	// 			printf("op: OP_IN  (,)   repeat: %d\n", v);
	// 			break;
	// 		case OP_JZ:
	// 			printf("op: OP_JZ  ([)   addr: %d\n", v);
	// 			break;
	// 		case OP_JNZ:
	// 			printf("op: OP_JNZ (])   addr: %d\n", v);
	// 			break;
	// 		default:
	// 			printf("ERROR: none instruction");
	// 			break;
	// 	}
	// }

	// char* buffer = malloc(2048);
	//
	// int i = 0;
	// while (i < tokens.lenght) {
	// 	int v = tokens.tokens[i].value;
	//
	// 	switch (tokens.tokens[i].op) {
	// 		case OP_INC:
	// 			(*buffer) += v;
	// 			break;
	// 		case OP_PTR:
	// 			buffer += v;
	// 			break;
	// 		case OP_OUT:
	// 			for (int j = 0; j < v; j++)
	// 				write(STDOUT_FILENO, buffer, 1);
	// 			break;
	// 		case OP_IN:
	// 			for (int j = 0; j < v; j++)
	// 				read(STDIN_FILENO, buffer, 1);
	// 			break;
	// 		case OP_JZ:
	// 			if (*buffer == 0) i = v;
	// 			break;
	// 		case OP_JNZ:
	// 			if (*buffer != 0) i = v;
	// 			break;
	// 		default:
	// 			printf("ERROR: none instruction");
	// 			break;
	// 	}
	// 	i++;
	// }

	generate_asm(tokens, 2048);
}
