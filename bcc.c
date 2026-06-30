#include "preamble.h"
#include "Parser.h"
#include "Lexer.h"
#include "helpers.h"
#include "Tacky.h"
#include "AssAST.h"

int size = 0;

/* void GenerateFunction(Programme *AST) { */
/* 		FILE *fp = fopen("ass.s", "w"); */

/* 		//fuction declaration */
/* 		fprintf(fp, ".globl %s\n%s:\n", AST->fun->name, AST->fun->name); */
		
/* 		//get the root expression */
/* 		Exp *exp = AST->fun->statement->exp;   */
/* 		fprintf(fp, "\tmovl $%d, %%eax\n", exp->term->factor->con->value); */
		
/* 		//check if the expression is a single value or a binary operator */

/* 		//Only if there are uniary operators on the factor */
/* 		if (exp->is_unop) { */
/* 				char *ops = exp->term->factor->unop->op; */
/* 				for (int i = 10; i<=0; i--) { */
/* 						if (ops[i] == '-') */
/* 								fprintf(fp, "\tneg %%eax\n"); */
/* 						else if (ops[i] == '~') */
/* 								fprintf(fp, "\tnot %%eax\n"); */
/* 						else if (ops[i] == '!') */
/* 								fprintf(fp, "cmpl $0, %%eax\nmovl $0, %%eax\nsete %%al\n"); */
/* 				}		 */
/* 		} */

/* 		fprintf(fp, "\tret\n"); */

/* 		fclose(fp); */
/* } */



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
		C_TokenArray *array;
		for (int i = 2; i < argc; i++) {
				if (strcmp(argv[i], "-t") == 0)
						print_tokens = 1;
				if (strcmp(argv[i], "-b") == 0)
						print_token_array = 1;
				if (strcmp(argv[i], "-r") == 0)
						print_return = 1;
		}
		/* Lexer */
		array = Lexer(argv[1]);

		/* Parser */
		C_Programme *c_prog = ParseProgramme(array);

		T_Programe *t_prog = EmitTacky(c_prog);

		Program *prog = ParseTackyPrograme(t_prog);
		
		CodeEmission(prog);




		/* TACKY generation */


		
	return 0;
}


