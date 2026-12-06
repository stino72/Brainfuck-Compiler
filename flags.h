#ifndef FLAGS_H
#define FLAGS_H

#include <stdbool.h>

typedef struct {
	bool* out;
	char* name;
	char short_name;
	char* description;
} flag;

typedef struct {
	char** out;
	char name;
	char* input_name;
	char* description;
} input_flag;

typedef struct {
	flag* flags;
	input_flag* input_flags;
	char* usage;
	int count;
	int input_c;
} flags_data;

flags_data flags_init(int flag_count, int input_flag_c, char* usage);
void flags_clean(flags_data* f);
void show_help(flags_data* flags, char* program_name, bool end);
void register_flag(flags_data* flags, bool* out, char* name, char short_name, char* description);
void register_input_flag(flags_data* flags, char** out, char name, char* input_name, char* description);
int parse_flags(flags_data f, int argc, char** argv);

#endif
