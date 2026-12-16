#include<stdio.h>
#include<stdlib.h>
#include "interpreter.h"
#include "parser.h"

static const char BFtest[] = ">++++++++[<+++++++++>-]<.>++++[<+++++++>-]<+.+++++++..+++.>>++++++[<+++++++>-]<++.------------.>++++++[<+++++++++>-]<+.<.+++.------.--------.>>>++++[<++++++++>-]<+.";
static const char BFtest2[] = "[][][]";

int main(int argc, char** argv) {
	if (argc < 2) {
		printf("Usage: %s <source.brainfuck>", argv[0]);
		exit(EXIT_FAILURE);
	}
	if (argc > 2) {
		printf("no multifile support yet :c\n");
		exit(EXIT_FAILURE);
	}
	/*unsigned long int programSize = 0;
	char* program = loadAndParseFile(argv[1], &programSize);
	runProgram(program, programSize);
	free(program);*/
	iArray arr;
	preprocessLoops(BFtest2, 7, &arr);
	for (int i = 0; i < arr.size; i++) {
		printf("%d\n", arr.items[i]);
	}
}