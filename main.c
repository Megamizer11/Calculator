#include <stdio.h>
#include "Lexer_C.h"
#include "Parser_C.h"

int main(int argc, const char *argv[]) {
    printf("Hello world\n");
    Token* tokens = NULL;
    int tokensCount = lexAnalysis("1-2*3", &tokens);
    for (int i = 0; i < tokensCount; i++) {
        print(tokens[i]);
    }
    printf("TOKENS_PTR: %p\nCOMPUTED_TOKENS_LENGTH: %d\nREAL_TOKENS_LENGTH: %d\nSIZEOF: ALL=%d, EL=%d\n", tokens, tokensCount, sizeof(tokens) / sizeof(tokens[0]), sizeof(*tokens), sizeof(tokens[0]));
    ExprNode* rootNode;
    parse(tokens, tokensCount, &rootNode);
    printNodeExpr(rootNode, 0);
    freeExprNode(rootNode);
    free(tokens);
    return 0;
}