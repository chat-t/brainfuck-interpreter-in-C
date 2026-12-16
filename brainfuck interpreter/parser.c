#include "parser.h"
#include<stdlib.h>
#include<string.h>
#include<errno.h>

static void logError(const char* msg) {
    fprintf(stderr, ANSI_COLOR_RED"ERROR:%s\n"ANSI_COLOR_RESET, msg);
}

static bool isBFValid(char character) {
    bool isValid = false;
    const char BFValidCharacters[8] = {
        '+', '-', '>', '<', '[', ']', ',', '.'
    };
    for (int i = 0; i < 8;i++) {
        if (character == BFValidCharacters[i]) {
            return true;
        }
    }
    return false;
}

static bool allocateString(char** string, unsigned int size){
    *string = (char*)malloc(sizeof(char) * (size + 1));
    if (!*string) {
        return false;
    }
    (*string)[size] = '\0';
    return true;
}

static void removesAllNonValidBFChars(char** string, unsigned int size) {
    int r = 0, w = 0;
    while (r < size) {
        if (isBFValid((*string)[r])) {
            (*string)[w] = (*string)[r];
            w++;
        }
        r++;
    }
    (*string)[w] = '\0';
}

char* loadAndParseFile(const char* filePath, unsigned long int* programSize) {
    FILE* BFptr = NULL;
    errno_t fopenErr = fopen_s(&BFptr, filePath, "rb");
    if (fopenErr) {
        logError("Couldn't open file!");
        perror("fopen_s");
        exit(EXIT_FAILURE);
    }
    fseek(BFptr, 0, SEEK_END);
    long int fileSize = ftell(BFptr);
    fseek(BFptr, 0, SEEK_SET);
    char* BFFile = NULL;
    if (!allocateString(&BFFile, fileSize)) {
        logError("Couldn't allocate string!");
        exit(EXIT_FAILURE);
    }
    size_t actualSize = fread(BFFile, sizeof(char), fileSize, BFptr);
    BFFile[actualSize] = '\0';
    removesAllNonValidBFChars(&BFFile, actualSize);
    *(programSize) = (unsigned long int) actualSize;
    return BFFile;
}