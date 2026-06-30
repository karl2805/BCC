#include "Tacky.h"
#include "Tokens.h"
#include "helpers.h"
#include <stdio.h>

static char* MakeTempory() {
		char *name = malloc(12 * sizeof(char));
		snprintf(name, 12, "tmp.%d", ID_count);
		return name;
}

static T_Unary_Kind ConvertC_UnOp(C_UnOp *op) {
		if (op->unop == '-')
				return T_UNARY_Negate;	
		else if (op->unop == '~')
				return T_UNARY_Complement;
}

T_Programe* EmitTacky(C_Programme *prog) {
	T_FuncDef *func_def = malloc(sizeof(T_FuncDef));
	func_def->func = malloc(sizeof(T_Function));

	func_def->func->ID = prog->fun->func->name;

	T_Programe *t_prog = malloc(sizeof(T_Programe));
	t_prog->func_def = func_def;
	T_InstructArray *inst_array;
	EmitTackyReturn(prog->fun->func->body, inst_array);

	t_prog->func_def->func->instruct_array = inst_array;	

	return t_prog;
}
	


/* Listing 2-10 */
T_Val* EmitTackyExp(C_Exp* exp, T_InstructArray *inst_array) {
		/* Make Necessary Objects */
		T_Val *val = malloc(sizeof(T_Val));
		T_Val *dst = calloc(1, sizeof(T_Val));
		T_Instruct *instruct = calloc(1, sizeof(T_Instruct));
		
		if (exp->kind == EXP_CONSTANT) {
				/* Set Value*/
				val->con = malloc(sizeof(T_Const));
				val->con->value = exp->con->value;
				val->kind = T_VAL_Constant;

				/* Make a T_Const type */
				T_Const *t_const = malloc(sizeof(T_Const));
				t_const->value = exp->con->value;

				return val;
		}

		if (exp->kind == EXP_UNOP) {
				if (inst_array == NULL)
						Fail("NULL passed to EmitTackyExp on UNOP");
				/* Its an UNOP, get the inner expression */
				C_Exp *inner_exp = calloc(1, sizeof(C_Exp));
				T_Val *src = EmitTackyExp(inner_exp, inst_array);

				char *dst_name = MakeTempory();
				dst->var->ID = dst_name;


				T_Unary *tacky_unary = malloc(sizeof(T_Unary));

				tacky_unary->kind = ConvertC_UnOp(exp->unop);

				tacky_unary->src = src;
				tacky_unary->dst = dst;
				
				instruct->unop = tacky_unary;
				instruct->kind = T_INST_UNARY;

				inst_array = AppendInstructArray(inst_array, instruct);
		}

		return dst;
}

void EmitTackyReturn(C_ReturnStatement *rs, T_InstructArray *inst_array) {
		T_Val *val = malloc(sizeof(T_Val));
		T_Return *ret = malloc(sizeof(T_Return));
		T_Instruct *instruct = calloc(1, sizeof(T_Instruct));

		inst_array = calloc(1, sizeof(T_InstructArray));
		inst_array->array = malloc(50 * sizeof(T_Instruct));

		val = EmitTackyExp(rs->exp, inst_array);

		/* Setup the Return Object*/
		ret->val = malloc(sizeof(T_Val));

		if (val->kind == T_VAL_Constant) {
				ret->val->con = val->con;	
				ret->val->kind = T_VAL_Constant;
		}
		
		/* Make the Return Instruction */
		instruct->ret = ret;
		instruct->kind = T_INST_RETURN;

		inst_array = AppendInstructArray(inst_array, instruct);
}
		
			
		



				



				
					
					
