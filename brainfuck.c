#include "brainfuck.h"
#include "flags.h"
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

// flags:
//  -f --file : input is a file path
//  -o <file name> : output file name
//  -b <buf size> : buffer size
//  -s --asm : output asm instead
//  -i --interpret : interpret and print output

char* read_file(char* file)
{
	FILE* fp = fopen(file, "r");
	if (fp == NULL) return NULL;

	if (fseek(fp, 0, SEEK_END) != 0) return NULL;

	long buf_size = ftell(fp);
	if (buf_size == -1) return NULL;

	char* content = calloc((buf_size + 1), sizeof(char));
	if (content == NULL) return NULL;

	if (fseek(fp, 0, SEEK_SET) != 0){
		free(content);
		return NULL;
	}

	fread(content, sizeof(char), buf_size, fp);
	if (ferror(fp) != 0) {
		free(content);
		return NULL;
	}

	fclose(fp);

	return content;
}

int main(int argc, char** argv)
{
	bool help = false;
	bool file = false;
	bool asm_out = false;
	bool inter = false;

	char* name = "bf";
	char* buf_size_str = "2048";

	flags_data f = flags_init(4, 2, "[Options] [Brainfuck]");
	register_flag(&f, &help, "help", 'h', "Shows help");
	register_flag(&f, &file, "file", 'f', "Takes the input as a file path");
	register_flag(&f, &asm_out, "asm", 's', "Outputs assembly code instead of executable");
	register_flag(&f, &inter, "interpret", 'i', "Interprets the Input");

	register_input_flag(&f, &name, 'o', "Executable name", "Sets the name of the created executable");
	register_input_flag(&f, &buf_size_str, 'b', "Buffer Size", "Sets the size of the buffer used. Default: 2048");

	parse_flags(f, argc - 1, argv);
	if (argc < 2 || help) show_help(&f, argv[0], true);
	if (argc == 2 && (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0)) show_help(&f, argv[0], true);

	flags_clean(&f);

	long buf_size = atol(buf_size_str);
	if (buf_size < 1) {
		fprintf(stderr, "Buffer Size must be a valid, positive, non-zero int\n");
		return 1;
	}

	char* bf = NULL;
	if (!file) {
		bf = argv[argc - 1];
	}
	else {
		bf = read_file(argv[argc - 1]);
		if (bf == NULL)
		{
			fprintf(stderr, "Failed to Read file %s\n", argv[argc - 1]);
			return 1;
		}
	}

	for (int i = 0; bf[i] != '\0'; i++) {
		if (isspace(bf[i])) bf[i] = ' ';
	}

	lexer_tokens tokens = lexer(bf);

	if (file) {
		free(bf);
	}

	int exit = 0;
	if (inter) {
		exit = interpret(tokens, buf_size);
	}
	else if (asm_out) {
		exit = generate_asm(tokens, buf_size, name);
	}
	else {
		exit = generate_elf(tokens, 2048, name);
	}
	free(tokens.tokens);
	return exit;
}
