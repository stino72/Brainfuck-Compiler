#include "flags.h"

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

flags_data flags_init(int flag_count, int input_flag_c, char* usage)
{
	flags_data f = {};

	f.usage = usage;
	f.count = 0;
	f.input_c = 0;
	f.flags = malloc(flag_count * sizeof(flag));
	if (f.flags == NULL) {
		return f;
	}
	f.input_flags = malloc(input_flag_c * sizeof(input_flag));
	if (f.flags == NULL) {
		free(f.flags);
		return f;
	}
	return f;
}

void flags_clean(flags_data* f)
{
	free(f->flags);
	free(f->input_flags);
}

void show_help(flags_data* flags, char* program_name, bool end)
{
	printf("Usage: %s %s\n", program_name, flags->usage);
	for (int i = 0; i < flags->count; i++) {
		flag f = flags->flags[i];
		printf("\033[1m  ");
		if (f.short_name != '\0') {
			printf("-%c", f.short_name);
		}
		else {
			printf("   ");
		}
		if (f.name != NULL) {
			if (f.short_name != '\0') {
				printf(",");
			}
			printf(" --%s", f.name);
		}
		printf("\033[22m\n");
		printf("\t %s\n", f.description);
	}

	for (int i = 0; i < flags->input_c; i++) {
		input_flag f = flags->input_flags[i];
		printf("\033[1m  ");
		printf("-%c [%s]", f.name, f.input_name);

		printf("\033[22m\n");
		printf("\t %s\n", f.description);
	}

	if (end) {
		flags_clean(flags);
		exit(1);
	}
}

void register_flag(flags_data* flags, bool* out, char* name, char short_name, char* description)
{
	if (out == NULL) return;
	if (name == NULL && short_name == '\0') return;

	flags->flags[flags->count] = (flag){
		out,
		name,
		short_name,
		description,
	};
	flags->count++;
}

void register_input_flag(flags_data* flags, char** out, char name, char* input_name, char* description)
{
	flags->input_flags[flags->input_c] = (input_flag){
		out,
		name,
		input_name,
		description,
	};
	flags->input_c++;
}

int parse_flag(flags_data f, char* flag)
{
	for (int i = 0; i < f.count; i++) {
		if (strcmp(flag, f.flags[i].name) == 0) {
			*f.flags[i].out = true;
			return 1;
		}
	}
	return 0;
}

int parse_short_flag(flags_data f, char flag)
{
	for (int i = 0; i < f.count; i++) {
		if (flag == f.flags[i].short_name) {
			*f.flags[i].out = true;
			return 1;
		}
	}
	return 0;
}

int parse_input_flag(flags_data f, char flag, char* next)
{
	for (int i = 0; i < f.input_c; i++) {
		if (flag == f.input_flags[i].name) {
			*f.input_flags[i].out = next;
			return 1;
		}
	}
	return 0;
}

int parse_flags(flags_data f, int argc, char** argv)
{
	for (int i = 1; i < argc; i++) {
		if (strncmp(argv[i], "--", 2) == 0) {
			parse_flag(f, &argv[i][2]);
		}
		else if (argv[i][0] != '-') continue;

		if (strlen(argv[i]) == 2 && i < argc - 1) {
			if (parse_input_flag(f, argv[i][1], argv[i + 1]))
			{
				i++;
				continue;
			}
		}

		for (int j = 1; argv[i][j] != '\0'; j++) {
			parse_short_flag(f, argv[i][j]);
		}
	}
	return 1;
}
