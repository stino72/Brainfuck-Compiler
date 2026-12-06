## Brainfuck Compiler

Brainfuck compiler writen in C, takes either a string of instructions or the path to a file and turns it into a runable* executable.

*it works on my machine ig ._.

### Compilation:

```
make brainfuck
```

### Flags:
```
Usage: ./brainfuck [Options] [Brainfuck]
  -h, --help
         Shows help
  -f, --file
         Takes the input as a file path
  -s, --asm
         Outputs assembly code instead of executable
  -i, --interpret
         Interprets the Input
  -o [Executable name]
         Sets the name of the created executable
  -b [Buffer Size]
         Sets the size of the buffer used. Default: 2048
```

Made by Stino ._.
