#include <string.h>

#include "utils.h"
#include "Parser_C.h"

// typedef union RunResult {
//     int integer;
// };

int runExprNode(ExprNode* node);

int runNumberNode(NumberNode* node) {
    int num = atoi(node->number.literal);
    return num;
}

int runBinNode(BinNode* node) {
    int left = runExprNode(node->left);
    int right = runExprNode(node->right);
    TokenTypeEnum tokenTypeOperatorValue = node->oper.tokenType.type;  // Значение (порядковый номер) оператора в TokenTypeEnum
    switch (tokenTypeOperatorValue) {
        case PLUS: return left + right;
        case MINUS: return left - right;
        case MULT: return left * right;
        case DIVIDE: return left / right;
        default:
            RAISE_ERROR(true, "runBinNode error: unknown tokenType value \"" + tokenTypeOperatorValue);
        }
    
    // raiseError(true, "runBinNode error: function was not finished for some reason");
    // printf("runBinNode error: function was not finished for some reason");
    return -1;
}

int runExprNode(ExprNode* node) {
    if (node->type == EXPR_NUMBER) {
        return runNumberNode(node->data.numberNode);
    } else if (node->type == EXPR_BINAR) {
        return runBinNode(node->data.binNode);
    }

    RAISE_ERROR(true, "runExprNode error: function was not finished for some reason");
    return -1;
}

void test(const char* expression) {
    Token* tokens = NULL;
    int tokensCount = lexAnalysis(expression, &tokens);
    for (int i = 0; i < tokensCount; i++) {
        print(tokens[i]);
    }
    // printf("TOKENS_PTR: %p\nCOMPUTED_TOKENS_LENGTH: %d\nREAL_TOKENS_LENGTH: %d\nSIZEOF: ALL=%d, EL=%d\n", tokens, tokensCount, sizeof(tokens) / sizeof(tokens[0]), sizeof(*tokens), sizeof(tokens[0]));
    ExprNode* rootNode;
    parse(tokens, tokensCount, &rootNode, expression);
    printNodeExpr(rootNode, 0);
    int result = runExprNode(rootNode);
    printf("RESULT: %d\n", result);
    freeExprNode(rootNode);
    free(tokens);
}

int solve(const char* expression) {
    Token* tokens = NULL;
    int tokensCount = lexAnalysis(expression, &tokens);
    ExprNode* rootNode;
    parse(tokens, tokensCount, &rootNode, expression);
    int result = runExprNode(rootNode);
    freeExprNode(rootNode);
    free(tokens);
    return result;
}