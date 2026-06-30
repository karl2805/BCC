#include "Parser.h"
#include "Tokens.h"

void Expect(TokenType expected, C_TokenArray *tokens, char* ErrorMsg);

/* <program> ::= <function> */
C_Programme* ParseProgramme(C_TokenArray* array) {
		C_Programme *programme = malloc(sizeof(C_Programme));
		C_FunDecl *funcdecl = ParseFunction(array);
		programme->fun = funcdecl;
		return programme;
}

/* <function> ::= "int" <identifier> "(" "void" ")" "{" <statement> "}" */
C_FunDecl* ParseFunction(C_TokenArray *array) {
		C_FunDecl *func_decl = calloc(1, sizeof(C_FunDecl));
		func_decl->func = calloc(1, sizeof(C_Function));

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
				strcpy(func_decl->func->name, "main");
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

		func_decl->func->body = ParseReturnStatement(array);

		if (array->data[pi].type != TOKEN_RBRACE) {
				fprintf(stderr, "Missing closing } in main fuction\n");
				exit(1);
		}
		else
				return func_decl;


}

/* <statement> ::= "return" <exp> ";" */
C_ReturnStatement* ParseReturnStatement(C_TokenArray *tokens) {
		C_ReturnStatement *statement = malloc(sizeof(C_ReturnStatement));	
		Expect(TOKEN_RETURN, tokens, "Statement must be a return statment");

		statement->exp = ParseExp(tokens);

		pi++;

		Expect(TOKEN_SEMICOLON, tokens, "Missing ;");

		pi++;

		return statement;
}	


/* Factor* ParseFactor(TokenArray *array) { */
/* restart: */
/* 		Token next = array->data[++pi]; */
/* 		static int unop_count = 0; */
/* 		static Factor *factor; */
/* 		if (unop_count == 0) { */
/* 				factor = malloc(sizeof(Factor)); */
/* 				factor->unop = malloc(sizeof(UnOp)); */
/* 				factor->unop_exist = 0; */
/* 		} */
/* 		if (next.type == TOKEN_OPENPAREN) { */
/* 				Exp *exp = ParseExp(array); */
/* 				if (array->data[++pi].type != TOKEN_CLOSEPAREN) */
/* 						Fail("Unbalanced Parens"); */

/* 				factor->exp_inparens = exp; */
/* 		} */

/* 		else if (IsUnOp(&next)) { */
/* 				factor->unop_exist = 1; */
/* 				factor->unop->op[unop_count] = ConvertToOp(&next); */
/* 				unop_count++; */
/* 				goto restart; */
/* 		} */

/* 		else if (next.type == TOKEN_CONSTANT) { */
/* 				factor->con->value = next.value; */
/* 				return factor; */
/* 		} */
/* 		else */
/* 				Fail("Parse Factor Function Fail"); */

/* } */

/* Term* ParseTerm(TokenArray *array) { */
/* 		Term *term = malloc(sizeof(Term)); */
/* 		Factor *fact = ParseFactor(array); */
/* 		Token next = array->data[pi + 1]; */
/* 		if (next.type == TOKEN_MULTI|| next.type == TOKEN_DIVIDE) { */
/* 				while (next.type == TOKEN_MULTI|| next.type == TOKEN_DIVIDE) { */
/* 						char op = ConvertToOp(&array->data[++pi]); */
/* 						Factor *next_fact = ParseFactor(array); */
/* 						BinOp binop = { .bin_op = op, .Lfact = fact, .Rfact = next_fact }; */
/* 						fact->exp_inparens->binop = &binop; */
/* 						next = array->data[pi + 1]; */
/* 				} */
/* 				term->binop = fact->exp_inparens->binop;	 */
/* 		} */

/* 		else  */
/* 				term->factor = fact;  */
/* 		return term; */
/* } */

/* <exp> ::= <int> | <unop> <exp> | "(" <exp> ")" */

char ParseOp(C_TokenArray *tokens) {
		pi++;
		if (tokens->data[pi].type == TOKEN_BITCOMP)
			return '~';		

		else if (tokens->data[pi].type == TOKEN_NEGATION)
				return '-';
		else 
				return ' ';
}
			
C_Exp* ParseExp(C_TokenArray *tokens) {
		C_Exp *exp = calloc(1, sizeof(C_Exp));
		C_Token next = tokens->data[pi + 1];

		/* if next token is a constant */
		if (next.type == TOKEN_CONSTANT)  {
				exp->con = malloc(sizeof(T_Const));
				exp->kind = EXP_CONSTANT;
				exp->con->value = next.value;
				pi++;
				return exp;
		}
		else if (next.type == TOKEN_BITCOMP || next.type == TOKEN_NEGATION) {
				char op = ParseOp(tokens);
				C_Exp *inner_exp = malloc(sizeof(C_Exp));
				inner_exp = ParseExp(tokens);
				exp->unop = &(C_UnOp){op, inner_exp};
				exp->kind = EXP_UNOP;
				pi++;
				return exp;
		}

		else if (next.type == TOKEN_OPENPAREN) {
				pi++;
				C_Exp *inner_exp = malloc(sizeof(C_Exp));
				inner_exp = ParseExp(tokens);
				Expect(TOKEN_CLOSEPAREN, tokens, "MisMatched Parenthesies");
				return inner_exp;
		}

		else { 
				Fail("Malformed Expression");
				return NULL;
		}
}

void Expect(TokenType expected, C_TokenArray *tokens, char* ErrorMsg) {
		C_Token actual = tokens->data[pi];
		if (actual.type != expected)
				Fail(ErrorMsg);
}
		
	
