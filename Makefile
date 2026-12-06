C_FILES = brainfuck.c lexer.c elf.c flags.c asm.c interpreter.c
FLAGS = -Wall -Wextra

brainfuck: $(C_FILES)
	cc $(C_FILES) $(FLAGS) -o brainfuck
