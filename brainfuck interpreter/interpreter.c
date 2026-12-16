#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

#include "interpreter.h"

static unsigned char tape[30000] = { 0 };


static void clearInputBuffer() {
	while (getchar() != '\n');
}

static void outputTape(int maxLen) {
	for (int i = 0; i < maxLen; i++) {
		printf("%c\n", tape[i]);
	}
}

void preprocessLoops(char* code, int size, iArray* array) {
	Stack checker;
	ArrayInit(&checker, 0);

	int leftbracket = 0;
	int rightbracket = 0;
	ArrayInit(array, size);
	/// [][][]
	for (int i = 0; i < size; i++) {
		if (code[i] == '[') {
			leftbracket = i;
			ArrayPush(&checker, i);
			array->items[i] = rightbracket;
		}
		else if (code[i] == ']') {
			rightbracket = i;
			ArrayPush(&checker, i);
			array->items[i] = leftbracket;
		}
	}
	if (checker.size % 2 != 0) {
		fprintf(stderr, "\nunequal amount of loops, an extra [ or ]\n");
		exit(EXIT_FAILURE);
	}
}

void runProgram(char* code, unsigned long int programSize) {
	iArray loopArray;
	preprocessLoops(code, programSize, &loopArray);
	int currCell = 0;
	int lastOpenLoop = 0;
	for (int i = 0; i < programSize; i++) {
		switch (code[i]) {
			case '+': {
				tape[currCell]++;
				tape[currCell] &= 255;
			} break;
			case '-': {
				tape[currCell]--;
				tape[currCell] &= 255;
			} break;
			case '>': {
				currCell++;
				currCell %= 30000;
			} break;
			case '<': {
				if (currCell == 0) {
					currCell = 29999;
				}
				else {
					currCell--;
				}
			} break;
			case '.': {
				putchar(tape[currCell]);
				fflush(stdout);
			} break;
			case ',': {
				int input = getchar();
				if (input == EOF) {
					exit(EXIT_SUCCESS);
				}
				else if (input == '\n') {
					tape[currCell] = '\n';
				}
				else {
					tape[currCell] = input;
					clearInputBuffer();
				}
			} break;
			case '[': {
				lastOpenLoop = i;
				if (tape[currCell] == 0) {
					i = loopArray.items[i];
				}
			} break;
			case ']': {
				if (tape[currCell] != 0) {
					i = lastOpenLoop;
				}
			} break;
		}
	}
}
