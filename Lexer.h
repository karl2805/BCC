#pragma once
#include "preamble.h"
#include "helpers.h"
C_TokenArray* Lexer(char* file);
char *ReadFile(const char *path);
char* FindNextReg(char *regs[], char *file, int no_regs);
char* RemoveWhiteSpace(char *str);
C_Token GetToken(char *token);

