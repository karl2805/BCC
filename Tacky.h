#pragma once
#define BIT(n) (1U << (n))
#include "Tokens.h"
#include "preamble.h"
#include <stdlib.h>

/* TACKY DEFININTION */

typedef struct T_Programe T_Programe;
typedef struct T_FuncDef T_FuncDef;
typedef struct T_Function T_Function;
typedef struct T_Instruct T_Instruct;
typedef struct T_Return T_Return;
typedef struct T_Unary T_Unary;
typedef struct T_Val T_Val;
typedef struct T_Const T_Const;
typedef struct T_Var T_Var;
typedef struct T_UnOP T_UnOP;
typedef struct T_InstructArray T_InstructArray;

/* Flags for each TACKY node */

struct T_Programe {
		T_FuncDef *func_def;
};

struct T_FuncDef {
		T_Function *func;
};

struct T_Function {
	   char *ID;
	   T_InstructArray *instruct_array;
};

typedef enum {
		T_INST_RETURN,
		T_INST_UNARY
}T_InstructKind;

struct T_Instruct {
		T_InstructKind kind;
		T_Return *ret;
		T_Unary *unop;
};

struct T_InstructArray {
		int count;
		T_Instruct *array;
};

struct T_Return {
		T_Val *val;
};

typedef enum {
		T_UNARY_Complement,
		T_UNARY_Negate
} T_Unary_Kind;

struct T_Unary {
		T_Unary_Kind kind;
		T_Val *src;
		T_Val *dst; 
};

typedef enum {
		T_VAL_Constant,
		T_VAL_Variable
} T_Val_Kind;

struct T_Val {
		T_Val_Kind kind;
		T_Const *con;
		T_Var *var;
};

struct T_Const {
		int value;
};

struct T_Var {
		char *ID;
};

T_Programe* EmitTacky(C_Programme *prog);

		

T_Val* EmitExpTacky(C_Exp* exp, T_InstructArray *instructarray);
void EmitTackyReturn(C_ReturnStatement *rs, T_InstructArray *inst_array);



