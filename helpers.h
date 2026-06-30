#pragma once
#include "Tokens.h"
#include "preamble.h"
#include "Tacky.h"

#define BIT_SET(var,bitNo) (var |= (1<<(bitNo)))
#define BIT_UNSET(var,bitNo) (var &= ~(1 << 0)

void Fail(char *ErrorMsg);
void PrintTokenArray(C_TokenArray *array);
void printArray(char arr[][10], int wc);
void print1DArray(C_UnOp arr[], int index);
char GetUnOperator(C_Token *tok);
int IsUnOp(C_Token *tok);
char ConvertToOp(C_Token *token);
char GetOperator(C_Token *tok);
int IsSchar(int sym);
void SkipWhiteSpace(int *c, FILE *fp);
char* GetTokenType(TokenType type);
T_InstructArray *AppendInstructArray(T_InstructArray *array, T_Instruct *append_item);
