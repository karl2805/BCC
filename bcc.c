#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>
#define IN 1 //inside a word
#define OUT 0 //outside a word

static int print_tokens = 0;
static int pi = 0;
int schar[] = {'(', ')', '{', '}', ';', '-', '~', '!', '+', '*', '/'};

int IsSchar(int sym) {
		for (int i = 0; i < sizeof(schar) / sizeof(schar[0]); i++) {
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

typedef enum {
		TOKEN_RETURN,
		TOKEN_INT,
		TOKEN_SEMICOLON,
		TOKEN_RBRACKET,
		TOKEN_OPENPAREN,
		TOKEN_CLOSEPAREN,
		TOKEN_RBRACE,
		TOKEN_LBRACE,
		TOKEN_LITERAL,
		TOKEN_MAINFUNCTION,
		TOKEN_BITCOMP,
		TOKEN_NEGATION,
		TOKEN_LOGNEGATION,
		TOKEN_ADDITION,
		TOKEN_SUB,
		TOKEN_MULTI,
		TOKEN_DIVIDE,
		INVALID
} TokenType;

char* GetTokenName(TokenType type) {
		switch (type){
				case 0: return("TOKEN_RETURN"); break;
				case 1: return("TOKEN_INT"); break;
				case 2: return("TOKEN_SEMICOLON"); break;
				case 3: return("TOKEN_RBRACKET"); break;
				case 4: return("TOKEN_OPENPAREN"); break;
				case 5: return("TOKEN_CLOSEPAREN"); break;
				case 6: return("TOKEN_RBRACE"); break;
				case 7: return("TOKEN_LBRACE"); break;
				case 8: return("TOKEN_LITERAL"); break;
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
typedef struct Exp Exp;
typedef struct TokenArray TokenArray;
typedef struct Token Token;
typedef struct Term Term;
typedef struct UnOp UnOp;
typedef struct Exp Exp;
typedef struct Factor Factor;
typedef struct BinOp BinOp;

struct Token {
		TokenType type;
		char *name;
		int value;
};

struct TokenArray {
		Token *data;
		int size;
		int capacity;
};

struct Factor {
		Exp *exp_inparens;
		UnOp *unop;
		Factor *fact;
		int value;
		int unop_exist;
};

struct Term {
		BinOp *binop;
		Factor* factor;
};

struct UnOp {
		char op[10];
		Factor *factor;
};

struct Exp {
		BinOp *binop;
		Term* term;
};

struct BinOp {
		char bin_op;
		Exp *Lexp;
		Exp *Rexp;
		Term *Lterm;
		Term *Rterm;
		Factor *Lfact;
		Factor *Rfact;
};

typedef struct {
		Exp *exp;
} Statement;

typedef struct {
		char name[20];
		Statement *statement;
} FunDecl;

typedef struct {
		FunDecl *fun;
} Programme;


void Fail(char *ErrorMsg) {
		fprintf(stderr, "%s", ErrorMsg);
		exit(1);
}
void PrintTokenArray(TokenArray *array) {
		for (int i = 0; i < array->size; i++) {
				printf("%s, name: %s, value: %d\n",GetTokenName(array->data[i].type), array->data[i].name, array->data[i].value);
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

void print1DArray(UnOp arr[], int index) {
		for (int i = 0; i < index; i++) {
				printf("%d-", arr[i].op);
		}
}

char GetUnOperator(Token *tok) {
		if (tok->type != TOKEN_BITCOMP && tok->type != TOKEN_NEGATION && tok->type != TOKEN_LOGNEGATION) {
				printf("Not Valid Uniary Operator\n");
				exit(1);
		}

		UnOp *op = malloc(sizeof(UnOp));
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
						break;
		}
}

int IsUnOp(Token *tok) {
		if (tok->type == TOKEN_BITCOMP || tok->type == TOKEN_NEGATION || tok->type == TOKEN_LOGNEGATION)
				return 1;
		else
				return 0;
}

char ConvertToOp(Token *token) {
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



TokenArray* lex(char* file) {
		FILE *fp = fopen(file, "r");

		int c = 0;
		int state;	

		//if the first character is not a space, state=IN
		char tokens[20][10];
		int wc = 0;
		int cc = 0;

		while (( c = fgetc(fp)) != EOF) {
				SkipWhiteSpace(&c, fp);	
				if (IsSchar(c)) {
special:
						tokens[wc][cc] = c;
						tokens[wc][++cc] = '\0';
						wc++;
						cc = 0;
						continue;
				}

				else {
						while (c != ' ' && c != '\n' && c != '\t') {
								if (c == EOF)
										goto done;
								if (IsSchar(c)) {
										tokens[wc][cc] = '\0';
										wc++;
										cc = 0;
										goto special;
								}

								tokens[wc][cc] = c;
								cc++;
								c =	fgetc(fp);
						}
						tokens[wc][cc] = '\0';
						wc++;
						cc = 0;
				}
		}
done:
		if (print_tokens)
				printArray(tokens, wc);

		TokenArray *tokenarray = malloc(sizeof(TokenArray));
		tokenarray->size = 0;
		tokenarray->capacity = 100;
		tokenarray->data = malloc(tokenarray->capacity * sizeof(Token));
		for (int i = 0; i < wc; i++) {
				if (strcmp(tokens[i], "int") == 0)
						tokenarray->data[i] = (Token){ TOKEN_INT, "int", -1 };
				else if (strcmp(tokens[i], "return") == 0)
						tokenarray->data[i] = (Token){ TOKEN_RETURN, "return", -1 };	
				else if (strcmp(tokens[i], "(") == 0)
						tokenarray->data[i] = (Token){ TOKEN_OPENPAREN, "(", -1 };	
				else if (strcmp(tokens[i], ")") == 0)
						tokenarray->data[i] = (Token){ TOKEN_CLOSEPAREN, ")", -1 };	
				else if (strcmp(tokens[i], "{") == 0)
						tokenarray->data[i] = (Token){ TOKEN_LBRACE, "{", -1 };				
				else if (strcmp(tokens[i], "}") == 0)
						tokenarray->data[i] = (Token){ TOKEN_RBRACE, "}", -1 };				
				else if (strcmp(tokens[i], ";") == 0)
						tokenarray->data[i] = (Token){ TOKEN_SEMICOLON, ";", -1 };				
				else if (strcmp(tokens[i], "main") == 0)
						tokenarray->data[i] = (Token){ TOKEN_MAINFUNCTION, "main", -1 };
				else if (strcmp(tokens[i], "-") == 0)
						tokenarray->data[i] = (Token){ TOKEN_NEGATION, "-", -1 };
				else if (strcmp(tokens[i], "~") == 0)
						tokenarray->data[i] = (Token){ TOKEN_BITCOMP, "~", -1 };
				else if (strcmp(tokens[i], "!") == 0)
						tokenarray->data[i] = (Token){ TOKEN_LOGNEGATION, "!", -1 };
				else if (strcmp(tokens[i], "+") == 0)
						tokenarray->data[i] = (Token){ TOKEN_ADDITION, "+", -1 };
				else if (strcmp(tokens[i], "*") == 0)
						tokenarray->data[i] = (Token){ TOKEN_MULTI, "*", -1 };
				else if (strcmp(tokens[i], "/") == 0)
						tokenarray->data[i] = (Token){ TOKEN_DIVIDE, "/", -1 };
				else if (isdigit(tokens[i][0])) {
						int num = atoi(tokens[i]);
						tokenarray->data[i] = (Token){ TOKEN_LITERAL, "Literal", num };				
				}
				else 
						tokenarray->data[i] = (Token){ INVALID, "INVALID", -1 };
		}	
		tokenarray->size = wc;
		return tokenarray;	
}

Term* ParseTerm(TokenArray *array);

Exp* ParseExp(TokenArray *array) {
		Exp *exp = malloc(sizeof(Exp));
		Term *term = ParseTerm(array);
		Token next = array->data[pi + 1];
		if (next.type == TOKEN_ADDITION || next.type == TOKEN_SUB) {
				while (next.type == TOKEN_ADDITION || next.type == TOKEN_SUB) {
						char op = ConvertToOp(&array->data[++pi]);
						Term *next_term = ParseTerm(array);
						BinOp binop = { .bin_op = op, .Lterm = term, .Rterm = next_term };
						term->binop = &binop;
						next = array->data[pi + 1];
				}
				exp->binop = term->binop;	
		}
		else
				exp->term = term;
		return exp;
}
Factor* ParseFactor(TokenArray *array);
Term* ParseTerm(TokenArray *array) {
		Term *term = malloc(sizeof(Term));
		Factor *fact = ParseFactor(array);
		Token next = array->data[pi + 1];
		if (next.type == TOKEN_MULTI|| next.type == TOKEN_DIVIDE) {
				while (next.type == TOKEN_MULTI|| next.type == TOKEN_DIVIDE) {
						char op = ConvertToOp(&array->data[++pi]);
						Factor *next_fact = ParseFactor(array);
						BinOp binop = { .bin_op = op, .Lfact = fact, .Rfact = next_fact };
						fact->exp_inparens->binop = &binop;
						next = array->data[pi + 1];
				}
		term->binop = fact->exp_inparens->binop;	
		}
		else 
			term->factor = fact; 
		return term;
}

Factor* ParseFactor(TokenArray *array) {
restart:
		Token next = array->data[++pi];
		static int unop_count = 0;
		static Factor *factor;
		if (unop_count == 0) {
				factor = malloc(sizeof(Factor));
				factor->unop = malloc(sizeof(UnOp));
				factor->unop_exist = 0;
		}
		if (next.type == TOKEN_OPENPAREN) {
				Exp *exp = ParseExp(array);
				if (array->data[++pi].type != TOKEN_CLOSEPAREN)
						Fail("Unbalanced Parens");

				factor->exp_inparens = exp;
		}

		else if (IsUnOp(&next)) {
				factor->unop_exist = 1;
				factor->unop->op[unop_count] = ConvertToOp(&next);
				unop_count++;
				goto restart;
		}

		else if (next.type == TOKEN_LITERAL) {
				factor->value = next.value;
				return factor;
		}
		else
				Fail("Parse Factor Function Fail");

}
				
Statement* ParseStatement(TokenArray *array) {
		Statement *statement = malloc(sizeof(Statement));	
		if (array->data[pi].type != TOKEN_RETURN) {
				fprintf(stderr, "Statement must begin with return\n");
				exit(1);
		}	

		if (array->data[pi + 1].type != TOKEN_LITERAL && 
						array->data[pi + 1].type != TOKEN_LOGNEGATION && 
						array->data[pi + 1].type != TOKEN_BITCOMP 
						&& array->data[pi + 1].type != TOKEN_NEGATION) {
				fprintf(stderr, "Return type must be a literal\n");
				exit(1);
		}

		else {
				statement->exp = ParseExp(array);
				pi++;
		}

		if (array->data[pi].type != TOKEN_SEMICOLON) {
				fprintf(stderr, "Missing ;\n");
				exit(1);
		}

		else
				pi++;

		if (array->data[pi].type == INVALID) {
				fprintf(stderr, "ERROR: Invalid Token\n");
				exit(1);
		}
		return statement;
}	

FunDecl* ParseFunction(TokenArray *array) {
		FunDecl *func = malloc(sizeof(FunDecl));

		if (array->data[pi].type != TOKEN_INT) {
				fprintf(stderr, "Function must return int\n");
				exit(1);
		}
		else
				pi++;
		if (array->data[pi].type != TOKEN_MAINFUNCTION) {
				fprintf(stderr, "No Main Function Found");
				exit(1);
		}
		else {
				strcpy(func->name, "main");
				pi++;
		}
		if (array->data[pi].type != TOKEN_OPENPAREN) {
				fprintf(stderr, "Syntax Error (");
				exit(1);
		}
		else
				pi++;

		if (array->data[pi].type != TOKEN_CLOSEPAREN) {
				fprintf(stderr, "Syntax Error )");
				exit(1);
		}
		else
				pi++;

		if (array->data[pi].type != TOKEN_LBRACE) {
				fprintf(stderr, "Missing { in function\n");
				exit(1);
		}
		else
				pi++;

		func->statement = ParseStatement(array);

		if (array->data[pi].type != TOKEN_RBRACE) {
				fprintf(stderr, "Missing closing } in main fuction\n");
				exit(1);
		}
		else
				return func;


}

Programme* ParseProgramme(TokenArray* array) {
		Programme *programme = malloc(sizeof(Programme));
		FunDecl *funcdecl = ParseFunction(array);
		programme->fun = funcdecl;
		return programme;
}
int size = 0;
/* Exp* GotoRootExp(Exp *exp) { */
		/* free(ops); */
        /* ops = malloc(10 * sizeof *ops); */
		/* if (exp->term == NULL) */
				/* return exp; */
		/* UnOp *tmp = realloc(ops, (size + 1) * sizeof(UnOp)); */
		/* ops = tmp; */
		/* if (exp->term->factor->unop != NULL) */
				/* ops[size++] = *exp->term->factor->unop; */
		/* Exp *temp_exp = malloc(sizeof(Exp)); */
		/* temp_exp->term = exp->term; */
		/* GotoRootExp(temp_exp); */
/* } */

					
void GenerateFunction(Programme *AST) {
		FILE *fp = fopen("ass.s", "w");

		//Function Declaration in Assembly
		fprintf(fp, ".globl %s\n%s:\n", AST->fun->name, AST->fun->name);
		//Function Body
		Exp *root = AST->fun->statement->exp;	
		fprintf(fp, "\tmovl $%d, %%eax\n", root->term->factor->value);

		//Only if there are uniary operators
		if (root->term->factor->unop_exist) {
				char *ops = root->term->factor->unop->op;
				for (int i = 10; i--; i == 0) {
						if (ops[i] == '-')
								fprintf(fp, "\tneg %%eax\n");
						else if (ops[i] == '~')
								fprintf(fp, "\tnot %%eax\n");
						else if (ops[i] == '!')
								fprintf(fp, "cmpl $0, %%eax\nmovl $0, %%eax\nsete %%al\n");
				}		
		}

		fprintf(fp, "\tret\n");

		fclose(fp);
}



int print_return = 0;
int print_token_array = 0;
int main(int argc, char *argv[]) {
		if (argc == 1){
				printf("No File Given");
				exit(1);
		}
		char *file = argv[1];
		size_t len = strlen(file);

		//check that its a .c file
		if (len < 2 || file[len - 1] != 'c' || file[len - 2] != '.') {
				printf("Must be C file!\n");
				exit(1);
		}
		TokenArray *array;
		for (int i = 2; i < argc; i++) {
				if (strcmp(argv[i], "-t") == 0)
						print_tokens = 1;
				if (strcmp(argv[i], "-b") == 0)
						print_token_array = 1;
				if (strcmp(argv[i], "-r") == 0)
						print_return = 1;
		}

		array = lex(argv[1]);
		Programme *prog = ParseProgramme(array);
		if (print_token_array) 
			PrintTokenArray(array);

		//GenerateFunction(prog);

		/* char compile[30] = "gcc ass.s -o "; */
		/* file[strlen(file) - 2] = '\0'; */
		/* strcat(compile, file); */
		/* system(compile); */

		/* if (print_return) { */
		/* 		char run[10] = "./"; */
		/* 		strcat(run, file); */
		/* 		int return_state = system(run); */
		/* 		printf("Exit State from Programme: %d\n", WEXITSTATUS(return_state)); */
		/* } */
	return 0;
}


