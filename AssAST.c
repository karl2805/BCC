#include "AssAST.h"
#include "Tacky.h"
#include "helpers.h"
#include <stdio.h>

Program* ParseTackyPrograme(T_Programe *t_prog) {
		Program* prog = malloc(sizeof(Program));
		prog->func = malloc(sizeof(Function));	
		prog->func->ID = t_prog->func_def->func->ID;

		InstructArray *inst_array = ParseTackyInstructionArray(t_prog->func_def->func->instruct_array);

		prog->func->instructions = inst_array;

		return prog;
}

static Mov* TwoT_ValMakeMove(T_Val *src, T_Val *dst) {
		Mov *mov = malloc(sizeof(Mov));
		mov->src->kind = OPERAND_VAL;
		mov->src->val->var->ID = src->var->ID;
		mov->src->val->value = src->con->value;

		mov->dst->kind = OPERAND_VAL;
		mov->dst->val->var->ID = src->var->ID;
		mov->dst->val->value = src->con->value;

		return mov;
}

static Mov* ValRegMakeMove(Val *src, Register dst_reg) {
		Mov *mov = malloc(sizeof(Mov));
		mov->src->kind = OPERAND_VAL;
		mov->src->val->var->ID = src->var->ID;
		mov->src->val->value = src->value;

		mov->dst->kind = OPERAND_REGISTER;
		mov->dst->reg = dst_reg;

		return mov;
}

static Mov* RegValMakeMove(Register src_reg, Val* dst) {
		Mov *mov = malloc(sizeof(Mov));

		mov->src->kind = OPERAND_REGISTER;
		mov->src->reg = src_reg;

		mov->dst->kind = OPERAND_VAL;
		mov->dst->val->var->ID = dst->var->ID;
		mov->dst->val->value = dst->value;

		return mov;
}

static Mov* StackRegMakeMove(Stack *src, Register dst_reg) {
		Mov *mov = malloc(sizeof(Mov));
		mov->src->kind = OPERAND_STACK;
		mov->src->stack->offset = src->offset;

		mov->dst->kind = OPERAND_REGISTER;
		mov->dst->reg = dst_reg;

		return mov;
}

static Mov* RegStackMakeMove(Register src_reg, Stack* dst) {
		Mov *mov = malloc(sizeof(Mov));

		mov->src->kind = OPERAND_REGISTER;
		mov->src->reg = src_reg;

		mov->dst->kind = OPERAND_STACK;
		mov->dst->stack->offset = dst->offset;

		return mov;
}


Instruction* ParseTackyInstruction(T_Instruct *t_instruct) {
		Instruction *instruct = calloc(1, sizeof(Instruction));
		if (t_instruct->kind == T_INST_RETURN) {

				instruct->mov = ValRegMakeMove(instruct->ret->val, REG_AX);
				instruct->kind = INST_MOV;

				return instruct;
		} 

		else if (t_instruct->kind == T_INST_UNARY) {
				T_Unary *t_unop = t_instruct->unop;

				Mov *mov = TwoT_ValMakeMove(t_instruct->unop->src, t_instruct->unop->dst); 

				Unary *unary = malloc(sizeof(Unary));
				
				/* Convert the operator kind */
				if (t_unop->kind == T_UNARY_Negate) 
						unary->kind = Neg;

				else if (t_unop->kind == T_UNARY_Complement)
						unary->kind = Not;

				if (t_unop->src->kind == T_VAL_Constant) {
						unary->dst->kind = OPERAND_IMM;
						unary->dst->imm = t_unop->src->con->value;
				}

				else if (t_unop->src->kind == T_VAL_Variable) {
						unary->dst->kind = OPERAND_PSEUDO;
						unary->dst->pseudo_ID->ID = t_unop->src->var->ID;
				}

				instruct->unary = unary;
				instruct->kind = INST_UNARY;

		}

		return instruct;

}

InstructArray* ParseTackyInstructionArray(T_InstructArray *t_inst_array) {
		InstructArray *inst_array = malloc(sizeof(InstructArray));		
		inst_array->count = t_inst_array->count + 1;
		/* Save first slot for AllocStack instruction */
		inst_array->array = malloc((t_inst_array->count + 1) * sizeof(Instruction));		
		
		/* i = 1 and i - 1 to save the first slot for the AllocStack instruction in the next phase */
		for (int i = 1; i < t_inst_array->count + 1; i++) {
				inst_array->array[i] = *ParseTackyInstruction(&t_inst_array->array[i]);
		}

		return inst_array;

}
				
typedef struct Key {
		int offset;
		char* ID;
} Key;


				
int offset = 4;
AllocateStack* ReplacePseudoRegs(InstructArray *instructs) {
		Key keys[100];
		for (int i = 0; i < instructs->count; i++) {
				Instruction *curr = &instructs->array[i];
				if (i > 100) {
					Fail("ReplacePseudoRegs Fail over 100!");	
				}
				if (curr->kind == INST_MOV) {
					if (curr->mov->src->kind == OPERAND_PSEUDO) {
						Stack *stack = malloc(sizeof(Stack));
						Key *key = malloc(sizeof(Key));
						
						stack->offset = -offset;

						key->offset = offset;
						key->ID = curr->mov->src->pseudo_ID->ID;
						Operand *op;
						op->kind = OPERAND_STACK;
						op->stack = stack;
						curr->mov->src = op;

						offset += 4;
					}

					if (curr->mov->dst->kind == OPERAND_PSEUDO) {
						Stack *stack = malloc(sizeof(Stack));
						Key *key = malloc(sizeof(Key));
						
						stack->offset = -offset;

						key->offset = offset;
						key->ID = curr->mov->dst->pseudo_ID->ID;

						Operand *op = malloc(sizeof(Operand));
						op->kind = OPERAND_STACK;
						op->stack = stack;
						curr->mov->dst = op;

						offset += 4;
					}
				}
				
				else if (curr->kind == INST_UNARY) {
						Stack *stack = malloc(sizeof(Stack));
						Key *key = malloc(sizeof(Key));

						stack->offset = -offset;

						key->offset = offset;
						key->ID = curr->mov->src->pseudo_ID->ID;

						Operand *op = malloc(sizeof(Operand));
						op->kind = OPERAND_STACK;
						op->stack = stack;
						curr->mov->dst = op;

						offset += 4;

				}	
		}
		
	AllocateStack *allocstack = malloc(sizeof(AllocateStack));
	allocstack->offset = offset;
	return allocstack;
}

static void InsertInstruction(InstructArray *array, Instruction* instruct, int index) {
		/* shift everything over one */
		for (int i = index; i < array->count; i++) {
				array->array[i] = array->array[i - 1];
		}

		array->array[index] = *instruct; 
		array->count++;
}

		

void FinalFix(InstructArray *instructs) {
	/* Creat the Alloc Instruction */
	AllocateStack *allocstack = ReplacePseudoRegs(instructs); 
	Instruction *alloc_inst = malloc(sizeof(Instruction));

	alloc_inst->kind = INST_ALLOCSTACK;
	alloc_inst->allocstack = allocstack;	

	instructs->array[0] = *alloc_inst;

	for (int i = 0; i < instructs->count; i++) {
			Instruction *curr = &instructs->array[i];
			if (curr->kind == INST_MOV) {
					Operand *src = curr->mov->src;
					Operand *dst = curr->mov->dst;
					if (src->kind == OPERAND_STACK && dst->kind == OPERAND_STACK) {
							curr->mov = StackRegMakeMove(src->stack, REG_R10D);
							Mov *new_mov = RegStackMakeMove(REG_R10D, src->stack);

							Instruction new_inst = { .kind = INST_MOV, .mov = new_mov };
							InsertInstruction(instructs, &new_inst, i);
					}
			}
	}
}




char* EmitOperand(Operand *op) {
		char *str = malloc(10 * sizeof(char));
		if (op->kind == OPERAND_IMM) {
				sprintf(str, "$%d", op->imm);
				return str; 
		}

		else if (op->kind == OPERAND_STACK) {
				sprintf(str, "-%d(%%rbp)", op->stack->offset);
				return str;
		}

		else if (op->kind == OPERAND_REGISTER) {
				if (op->reg == REG_AX)
						sprintf(str, "%%eax");
				else if (op->reg == REG_R10D)
						sprintf(str, "%%r10d");
				else {
						Fail("Not valid Register");
						return NULL;
				}

				return str;
		}

		else {
				Fail("Not valid Operand");
				return NULL;
		}
}

static char* EmitOperator(un_op op) {
		if (op == Neg) 
				return "negl";
		else if (op == Not)
				return "notl";
		else
				return NULL;
}
				
		
void CodeEmission(Program *prog) {
	FILE *fp = fopen("ass.s", "w");
	
	/* Print Function Definition*/
	fprintf(fp, ".globl %s\n%s", prog->func->ID, prog->func->ID);
	fprintf(fp, "\n\tpushq %%rbp\n\tmovq %%rsp, %%rbp");
	
	InstructArray *instructs = prog->func->instructions;

	for (int i = 0; i < instructs->count; i++) {
			Instruction *curr = &instructs->array[i];
			
			/* Print Instructions */
			if (curr->kind == INST_MOV) 
					fprintf(fp, "\n\tmovl %s, %s", EmitOperand(curr->mov->src), EmitOperand(curr->mov->dst));

			else if (curr->kind == INST_RETURN)
					fprintf(fp, "movq\t%%rbp, %%rsp\npopq\t%%rbp\nret");

			else if (curr->kind == INST_UNARY) {
					fprintf(fp, "\n%s\t%s", EmitOperator(curr->unary->kind), EmitOperand(curr->unary->dst)); 
			}
	}
}

					
			

			
					


	
							
							

		

						

						







				



