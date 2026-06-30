#pragma once
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "Tokens.h"
#define IN 1 //inside a word
#define OUT 0 //outside a word
extern int ID_count;
extern int print_tokens;
extern int pi;
extern int schar[11];
