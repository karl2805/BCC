#include "Lexer.h"
#include <regex.h>
#include "Tokens.h"
#include "helpers.h"

#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *ReadFile(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);

    char *buffer = malloc(size + 1);
    if (!buffer) {
        fclose(f);
        return NULL;
    }

    fread(buffer, 1, size, f);
    buffer[size] = '\0';   // null-terminate

    fclose(f);
    return buffer;
}
static int no_regs = 17;
static char *regs[17] = { "[a-zA-Z_]\\w*\\b",  /* Identifier*/
					"[0-9]\\+\\b",        /* Constant */
					"int\\b", 		   /* int keyword */	
					"void\\b",		   /* void keyword */
					"return\\b",        /* return keyword */
					"(",
					")",
					"{",
					"}",
					";",
					"-",
					"--",
					"~",
					"!",
					"+",
					"/",
					"*" };

char* FindNextReg(char *regs[], char *file, int no_regs) {
		regex_t reegex;
		char *matches[no_regs];
		for (int i = 0; i < no_regs; i++) {
				matches[i] = malloc(50);  // or some safe max size
		}
		for (int i = 0;  i < no_regs; i++) {
				regmatch_t pmatch[1];
				regcomp( &reegex, regs[i], 0 );
				int value = regexec(&reegex, file, 1, pmatch, 0);

				if (value == 0 && pmatch[0].rm_so == 0) {
						int len = pmatch[0].rm_eo - pmatch[0].rm_so;

						matches[i] = malloc(len + 1);

						strncpy(matches[i], file + pmatch[0].rm_so, len);
						matches[i][len] = '\0';
				}
				else { 
						matches[i] = "";
						continue;
				}
				regfree(&reegex);
		}
		size_t curr_size = 0;
		size_t max_size = 0;
		int max_index = 0;
		/* Find the largest match */
		for (int i = 0; i < no_regs; i++) {
				curr_size = strlen(matches[i]);

				if (curr_size > max_size) {
						max_size = curr_size;
						max_index = i;
				}
		}
		if (strcmp(matches[max_index], "") == 0)  
				Fail("Lexer Error");
		
		return matches[max_index];
}
char* RemoveWhiteSpace(char *str) {
		int i = 0;
		while (str[i] == ' ' || str[i] == '\t' || str[i] == '\n')
				str++;
		return str;
}

C_Token GetToken(char *token) {
				if (strcmp(token, "int") == 0)
						return (C_Token){ TOKEN_INT, "int", -1 };
				else if (strcmp(token, "return") == 0)
						return  (C_Token){ TOKEN_RETURN, "return", -1 };	
				else if (strcmp(token, "(") == 0)
						return  (C_Token){ TOKEN_OPENPAREN, "(", -1 };	
				else if (strcmp(token, ")") == 0)
						return  (C_Token){ TOKEN_CLOSEPAREN, ")", -1 };	
				else if (strcmp(token, "{") == 0)
						return  (C_Token){ TOKEN_LBRACE, "{", -1 };				
				else if (strcmp(token, "}") == 0)
						return  (C_Token){ TOKEN_RBRACE, "}", -1 };				
				else if (strcmp(token, ";") == 0)
						return  (C_Token){ TOKEN_SEMICOLON, ";", -1 };				
				else if (strcmp(token, "main") == 0)
						return  (C_Token){ TOKEN_MAINFUNCTION, "main", -1 };
				else if (strcmp(token, "-") == 0)
						return  (C_Token){ TOKEN_NEGATION, "-", -1 };
				else if (strcmp(token, "--") == 0)
						return  (C_Token){ TOKEN_DECREMENT, "--", -1 };
				else if (strcmp(token, "~") == 0)
						return  (C_Token){ TOKEN_BITCOMP, "~", -1 };
				else if (strcmp(token, "!") == 0)
						return  (C_Token){ TOKEN_LOGNEGATION, "!", -1 };
				else if (strcmp(token, "+") == 0)
						return  (C_Token){ TOKEN_ADDITION, "+", -1 };
				else if (strcmp(token, "*") == 0)
						return  (C_Token){ TOKEN_MULTI, "*", -1 };
				else if (strcmp(token, "/") == 0)
						return  (C_Token){ TOKEN_DIVIDE, "/", -1 };
				else if (isdigit(token[0])) {
						int num = atoi(token);
						return (C_Token){ TOKEN_CONSTANT, "Const", num };				
				}
				else 
						return (C_Token){ INVALID, "INVALID", -1 };
		}	

C_TokenArray* Lexer(char *filepath) {
		C_TokenArray *tokens = malloc(sizeof(C_TokenArray));
		tokens->data = malloc(50 * sizeof(C_Token));

		char *file = ReadFile(filepath);
		file = RemoveWhiteSpace(file);

		int token_index = 0;
		while (strlen(file) > 0) {
				char *next_tok = FindNextReg(regs, file, no_regs);
				printf("%s\n", next_tok);

				file += strlen(next_tok);
				file = RemoveWhiteSpace(file);

				//Create C_Token
				tokens->data[token_index] = GetToken(next_tok);
				token_index++;
		}

		return tokens;
}

