#pragma once
#include "preamble.h"
#define BIT(n) (1U << (n))
/* Tokens.h */
typedef enum {
		TOKEN_RETURN,
		TOKEN_INT,
		TOKEN_SEMICOLON,
		TOKEN_RBRACKET,
		TOKEN_OPENPAREN,
		TOKEN_CLOSEPAREN,
		TOKEN_RBRACE,
		TOKEN_LBRACE,
		TOKEN_CONSTANT,
		TOKEN_MAINFUNCTION,
		TOKEN_BITCOMP,
		TOKEN_NEGATION,
		TOKEN_DECREMENT,
		TOKEN_LOGNEGATION,
		TOKEN_ADDITION,
		TOKEN_SUB,
		TOKEN_MULTI,
		TOKEN_DIVIDE,
		INVALID
} TokenType;

typedef struct C_Exp C_Exp;
typedef struct C_TokenArray C_TokenArray;
typedef struct C_Token C_Token;
typedef struct C_Term C_Term;
typedef struct C_UnOp C_UnOp;
typedef struct C_Exp C_Exp;
typedef struct C_Factor C_Factor;
typedef struct C_BinOp C_BinOp;
typedef struct C_Constant C_Constant;
typedef struct C_ReturnStatement C_ReturnStatement;
typedef struct C_FunDecl C_FunDecl;
typedef struct C_Programme C_Programme;
typedef struct C_Function C_Function;

struct C_Token {
		TokenType type;
		char *name;
		int value;
};

struct C_TokenArray {
		C_Token *data;
		int size;
		int capacity;
};



/* AST DEFINITION */


struct C_Programme {
		C_FunDecl *fun;
};

struct C_FunDecl {
		C_Function *func;
};

struct C_Function {
		char name[20];
		C_ReturnStatement *body;
};

struct C_ReturnStatement{
		C_Exp *exp;
};

typedef enum {
		EXP_CONSTANT = 0,
		EXP_UNOP
} EXP_KIND;

struct C_Exp {
	EXP_KIND kind;
	C_Constant *con;
	C_UnOp *unop;
};

struct C_Constant {
		int value;
};

struct C_UnOp {
		char unop;
		C_Exp *exp;
};






		

   			   









