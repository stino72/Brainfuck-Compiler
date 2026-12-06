#include "brainfuck.h"
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

int interpret(lexer_tokens tokens, long buf_size)
{
	char* buffer = calloc(buf_size, sizeof(char));
	if (buffer == NULL) return 1;
	char* start = buffer;

	int i = 0;
	while (i < tokens.lenght) {
		int v = tokens.tokens[i].value;

		switch (tokens.tokens[i].op) {
			case OP_INC:
				(*buffer) += v;
				break;
			case OP_PTR:
				buffer += v;
				break;
			case OP_OUT:
				for (int j = 0; j < v; j++)
					write(STDOUT_FILENO, buffer, 1);
				break;
			case OP_IN:
				for (int j = 0; j < v; j++)
					read(STDIN_FILENO, buffer, 1);
				break;
			case OP_JZ:
				if (*buffer == 0) i = v;
				break;
			case OP_JNZ:
				if (*buffer != 0) i = v;
				break;
			default:
				printf("ERROR: none instruction");
				break;
		}
		i++;
	}

	free(start);

	return 0;
}
