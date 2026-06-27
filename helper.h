
char* GetTokenName(TokenType type) {
		switch (type){
				case 0: return("TOKEN_RETURN"); break;
				case 1: return("TOKEN_INT"); break;
				case 2: return("TOKEN_SEMICOLON"); break;
				case 3: return("TOKEN_RBRACKET"); break;
				case 4: return("TOKEN_LBRACKET"); break;
				case 5: return("TOKEN_RBRACE"); break;
				case 6: return("TOKEN_LBRACE"); break;
				case 7: return("TOKEN_LITERAL"); break;
				case 8: return("TOKEN_MAINFUNCTION"); break;
				case 9: return("TOKEN_BITCOMP"); break;
				case 10: return("TOKEN_NEGATION"); break;
				case 11: return("TOKEN_LOGNEGATION"); break;
				case 12: return("TOKEN_ADDITION"); break;
				case 13: return("TOKEN_MULTI"); break;
				case 14: return("TOKEN_DIVIDE"); break;
				default: return("INVALID");
		}
}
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
						printf("-");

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

UnOp* GetOperator(Token *tok) {
		if (tok->type != TOKEN_BITCOMP && tok->type != TOKEN_NEGATION && tok->type != TOKEN_LOGNEGATION) {
				printf("Not Valid Uniary Operator\n");
				exit(1);
		}

		UnOp *op = malloc(sizeof(UnOp));
		switch (tok->type){
				case TOKEN_BITCOMP:
						op->op = '~';
						break;
				case TOKEN_LOGNEGATION:
						op->op = '!';
						break;
				case TOKEN_NEGATION:
						op->op = '-';
						break;
				default:
						break;
		}
		return op;
}
