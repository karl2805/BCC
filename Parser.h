#pragma once
#include "preamble.h"
#include "helpers.h"
C_Programme* ParseProgramme(C_TokenArray* array);
C_FunDecl* ParseFunction(C_TokenArray *array);
C_ReturnStatement* ParseReturnStatement(C_TokenArray *array);
C_Factor* ParseFactor(C_TokenArray *array);
C_Term* ParseTerm(C_TokenArray *array);
C_Exp* ParseExp(C_TokenArray *array);
