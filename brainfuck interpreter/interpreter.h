#ifndef INTERPRETER_DEF
#define INTERPRETER_DEF

#define DYNAMIC_ARRAYS_IMPLEMENTATION
#include "dynArrays.h"

DEFINE_ARRAY(int, Stack)
DEFINE_ARRAY(int, iArray)
void runProgram(char* code, unsigned long int programSize);
static void clearInputBuffer();
static void outputTape(int maxLen);
void preprocessLoops(char* code, int size, iArray* array);

#endif 

