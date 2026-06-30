#include "helpers.h"
#include "Tokens.h"
#include <stdlib.h>

void Fail(char *ErrorMsg) {
		fprintf(stderr, "%s", ErrorMsg);
		exit(1);
}

void PrintTokenArray(C_TokenArray *array) {
		for (int i = 0; i < array->size; i++) {
				printf("%s, name: %s, value: %d\n",GetTokenType(array->data[i].type), array->data[i].name, array->data[i].value);

		}
		printf("\n");
}

void printArray(char arr[][10], int wc) {
		for (int i = 0; i < wc; i++) {
				if (i != 0)
						printf("_");

				for (int j = 0; arr[i][j] != '\0'; j++) {

						printf("%c", arr[i][j]);

				}
		}

		printf("\n");
}

void print1DArray(C_UnOp arr[], int index) {
		for (int i = 0; i < index; i++) {
				printf("%s-", &arr[i].unop);
		}
}

char GetUnOperator(C_Token *tok) {
		if (tok->type != TOKEN_BITCOMP && tok->type != TOKEN_NEGATION && tok->type != TOKEN_LOGNEGATION) {
				printf("Not Valid Uniary Operator\n");
				exit(1);
		}

		
		switch (tok->type){
				case TOKEN_BITCOMP:
						return '~';
						break;
				case TOKEN_LOGNEGATION:
						return '!';
						break;
				case TOKEN_NEGATION:
						return '-';
						break;
				default:
						return ' ';
						break;
		}
}

int IsUnOp(C_Token *tok) {
		if (tok->type == TOKEN_BITCOMP || tok->type == TOKEN_NEGATION || tok->type == TOKEN_LOGNEGATION)
				return 1;
		else
				return 0;
}

char ConvertToOp(C_Token *token) {
		switch (token->type) {
				case TOKEN_BITCOMP:
						return '~';
				case TOKEN_NEGATION:
						return '-';
				case TOKEN_ADDITION:
						return '+';
				case TOKEN_LOGNEGATION:
						return '!';
				case TOKEN_SUB:
						return '-';
				case TOKEN_DIVIDE:
						return '/';
				case TOKEN_MULTI:
						return '*';
				default:
						return '1';
		}
}


char GetOperator(C_Token *tok) {
		if (tok->type != TOKEN_BITCOMP && tok->type != TOKEN_NEGATION && tok->type != TOKEN_LOGNEGATION) {
				printf("Not Valid Uniary Operator\n");
				exit(1);
		}

		
		switch (tok->type){
				case TOKEN_BITCOMP:
						return '~';
						break;
				case TOKEN_LOGNEGATION:
						return '!';
						break;
				case TOKEN_NEGATION:
						return '-';
						break;
				default:
						return ' ';
						break;
		}
		
}

int IsSchar(int sym) {
		for (long unsigned int i = 0; i < sizeof(schar) / sizeof(schar[0]); i++) {
				if (sym == schar[i])
						return 1;
		}

		return 0;
}

void SkipWhiteSpace(int *c, FILE *fp) {
		while (*c == ' ' || *c == '\n' || *c == '\t') {
				*c = fgetc(fp);
		}
}

char* GetTokenType(TokenType type) {
		switch (type){
				case 0: return("TOKEN_RETURN"); break;
				case 1: return("TOKEN_INT"); break;
				case 2: return("TOKEN_SEMICOLON"); break;
				case 3: return("TOKEN_RBRACKET"); break;
				case 4: return("TOKEN_OPENPAREN"); break;
				case 5: return("TOKEN_CLOSEPAREN"); break;
				case 6: return("TOKEN_RBRACE"); break;
				case 7: return("TOKEN_LBRACE"); break;
				case 8: return("TOKEN_CONSTANT"); break;
				case 9: return("TOKEN_MAINFUNCTION"); break;
				case 10: return("TOKEN_BITCOMP"); break;
				case 11: return("TOKEN_NEGATION"); break;
				case 12: return("TOKEN_LOGNEGATION"); break;
				case 13: return("TOKEN_ADDITION"); break;
				case 14: return("TOKEN_SUB"); break;
				case 15: return("TOKEN_MULTI"); break;
				case 16: return("TOKEN_DIVIDE"); break;
				default: return("INVALID");
		}
}

T_InstructArray* AppendInstructArray(T_InstructArray *array, T_Instruct *append_item) {
		int *count = &array->count;
		T_Instruct *tmp = realloc(array->array, (*count + 1) * sizeof(T_Instruct));

		if (tmp != NULL) {
				array->array = tmp;
				/* If its the first element, don't increment first */
				if (*count != 0)
						*count = *count + 1; 	
				array->array[*count] = *append_item;

				return array;
		}

		else {
				Fail("Append Instruct Array Fail");
		}
}
		
