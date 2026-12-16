#ifndef PARSER_DEF
#define PARSER_DEF

#define ANSI_COLOR_RED     "\033[48;2;255;0;0"
#define ANSI_COLOR_YELLOW  "\0331b[33m"
#define ANSI_COLOR_BLUE    "\0331b[34m"
#define ANSI_COLOR_RESET   "\033[48;2;0;0;0"

#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>


static void logError(const char* msg);
static bool isBFValid(const char character);
static bool allocateString(char** string, unsigned int size);
static void removesAllNonValidBFChars(char** string, unsigned int size);
char* loadAndParseFile(const char* filePath, unsigned long int* programSize);

#endif