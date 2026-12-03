#include "brainfuck.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define TOKENS 64
#define STACK 64

void add_token(lexer_tokens* tokens, token t)
{
	if (t.op == OP_NONE) return;
	if (t.op != OP_JNZ && t.op != OP_JZ && t.value == 0) return;

	int l = tokens->lenght;

	if (t.op == OP_IN && tokens->tokens[l - 1].op == OP_INC) {
		tokens->tokens[l - 1] = t;
		return;
	}

	if (t.op != OP_JNZ && t.op != OP_JZ && t.op == tokens->tokens[l - 1].op) {
		tokens->tokens[l - 1].value += t.value;

		if (tokens->tokens[l - 1].value == 0) {
			tokens->lenght--;
		}
		return;
	}

	if (l >= tokens->max) {
		tokens->max += TOKENS;
		tokens->tokens = realloc(tokens->tokens, tokens->max * sizeof(token));
		if (tokens->tokens == NULL) exit(1);
	}

	tokens->tokens[tokens->lenght] = t;
	tokens->lenght++;
}

int token_flush(lexer_tokens* tokens, token* t, operation op, int index)
{
	if (t->op != op) {
		add_token(tokens, *t);
		t->op = op;
		t->value = 0;
		t->pos = index;
		return 1;
	}
	return 0;
}

void stack_push(stack* s, stack_element elem)
{
	if (s->lenght >= s->max) {
		s->max += STACK;
		s->elements = realloc(s->elements, s->max * sizeof(stack_element));
		if (s->elements == NULL) exit(1);
	}

	s->elements[s->lenght] = elem;
	s->lenght++;
}

stack_element* stack_pop(stack* s)
{
	if (s->lenght == 0) {
		return NULL;
	}

	s->lenght--;
	return &s->elements[s->lenght];
}

// TODO: dont hard code it for ,
int token_width(token t, char* bf)
{
	char* tokens = "+-<>.[]";

	int w = 0;
	int s = t.pos;

	while (bf[s + w] && strchr(tokens, bf[s + w]) == NULL) {
		w++;
	}

	return w;
}

void print_warning(int pos, char* bf, char* warn, int w)
{
	printf("\033[33m\033[1mWarning: %s at: %d\033[0m\n", warn, pos);

	int offset = 7;
	if (pos < offset) {
		offset = pos;
	}

	printf("  %.15s\n", &bf[pos - offset]);
	printf("  \033[33m\033[1m%*s", offset + 1, "^");

	for (int i = 0; i < w && i < 14 - 0; i++) {
		printf("~");
	}

	printf("\033[0m\n");
}

void print_error(int pos, char* bf, char* error, int w)
{
	printf("\033[31m\033[1mError: %s at: %d\033[0m\n", error, pos);

	int offset = 7;
	if (pos < offset) {
		offset = pos;
	}

	printf("  %.15s\n", &bf[pos - offset]);
	printf("  \033[31m\033[1m%*s", offset + 1, "^");

	for (int i = 0; i < w && i < 14 - 0; i++) {
		printf("~");
	}

	printf("\033[0m\n");
}

lexer_tokens lexer(char* bf)
{
	lexer_tokens tokens = {malloc(TOKENS * sizeof(token)), 0, TOKENS};
	if (tokens.tokens == NULL) exit(1);

	token t = {0};
	for (int i = 0; bf[i]; i++) {
		char c = bf[i];

		if (c == '+' || c == '-') {
			token_flush(&tokens, &t, OP_INC, i);
			t.value += (c == '+' ? 1 : -1);
		}
		else if (c == '<' || c == '>') {
			token_flush(&tokens, &t, OP_PTR, i);
			t.value += (c == '>' ? 1 : -1);
		}
		else if (c == '.') {
			token_flush(&tokens, &t, OP_OUT, i);
			t.value++;
		}
		else if (c == ',') {
			token_flush(&tokens, &t, OP_IN, i);
			t.value++;
		}
		else if (c == '[') {
			if (!token_flush(&tokens, &t, OP_JZ, i))
				add_token(&tokens, t);
		}
		else if (c == ']') {
			if (!token_flush(&tokens, &t, OP_JNZ, i))
				add_token(&tokens, t);
		}
	}
	add_token(&tokens, t);

	stack s = {malloc(STACK * sizeof(stack_element)), 0, STACK};
	if (s.elements == NULL) exit(1);
	stack_element in = {0};
	stack_element* out = NULL;

	bool error = false;

	for (int i = 0; i < tokens.lenght; i++) {
		token* t = &tokens.tokens[i];
		switch (t->op) {
			case OP_IN:
				if (t->value != 1) {
					print_warning(t->pos + 1, bf, "Duplicate Input", token_width(*t, bf) - 2);
				}
				break;
			case OP_JZ: // [
				in = (stack_element){t, i};
				stack_push(&s, in);
				break;
			case OP_JNZ: // ]
				out = stack_pop(&s);
				if (out == NULL) {
					print_error(t->pos, bf, "Missing Opening Bracket", 0);
					error = true;
					continue;
				}
				out->token->value = i;
				t->value = out->addr;
				break;
			default:
				break;
		}
	}

	for (int i = 0; i < s.lenght; i++) {
		token t = *s.elements[i].token;

		print_error(t.pos, bf, "Missing Closing Bracket", 0);
		error = true;
	}

	free(s.elements);

	if (error) exit(1);

	return tokens;
}
