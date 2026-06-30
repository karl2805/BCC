#pragma once
#include "Tacky.h"

typedef struct Program Program;
typedef struct Function Function;
typedef struct FuncDef A_Func_Def;
typedef struct Mov Mov;
typedef struct Instruction Instruction;
typedef struct InstructArray InstructArray;
typedef struct UnOp UnOp;
typedef struct Unary Unary;
typedef struct AllocateStack AllocateStack;
typedef struct Reg Reg;
typedef struct Ret Ret;
typedef struct Operand Operand;
typedef struct Imm Imm;
typedef struct Reg Reg;
typedef struct Val Val;
typedef struct Var Var;
typedef struct Pseudo Pseudo;
typedef struct Stack Stack;


typedef enum {
    REG_AX = 0,
	REG_R10D,
    REG_BX,
    REG_CX,
    REG_DX,
    REG_BP,
    REG_SP
} Register;

typedef enum {
    OPERAND_REGISTER,
	OPERAND_IMM,
	OPERAND_LABEL,
	OPERAND_VAL,
	OPERAND_PSEUDO,
	OPERAND_STACK
} OperandKind;

struct Val {
		Var *var;
		int value;
};

struct Var {
		char *ID;
};

struct Operand {
    OperandKind kind;

    union {
        Register reg;
		Pseudo *pseudo_ID;
		Val *val;
		Stack *stack;
		int imm;
        const char *label;
    };
};

typedef enum un_op {
		Neg = 0,
		Not
} un_op;

typedef enum reg {
		AX = 0,
		R10
} reg;

struct Imm {
		int value;
};

struct Pseudo {
		char* ID;
};

struct Stack {
		int offset;
};

struct Reg {
		reg reg;
};

struct Program {
		Function *func;
};

struct Function {
		char *ID;
		InstructArray *instructions;
};

struct Mov {
		Operand *src;
		Operand *dst;
};

struct InstructArray {
		char count;
		Instruction *array;
};

typedef enum {
		INST_MOV,
		INST_UNARY,
		INST_ALLOCSTACK,
		INST_RETURN
} InstructionKind;

struct Instruction {
		InstructionKind kind;
		Mov *mov;
		Unary *unary;
		AllocateStack *allocstack;
		Ret *ret;
};

struct Unary {
		un_op kind;
		Operand *dst;
};

struct AllocateStack {
		int offset;	
};

struct Ret {
	Val *val;
};

Program* ParseTackyPrograme(T_Programe *t_prog);

Instruction* ParseTackyInstruction(T_Instruct *t_instruct);
InstructArray* ParseTackyInstructionArray(T_InstructArray *t_inst_array);
AllocateStack* ReplacePseudoRegs(InstructArray *instructs);
void FinalFix(InstructArray *instructs);
char* EmitOperand(Operand *op);
void CodeEmission(Program *prog);
		
		


















