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
        // default:
        //     raiseError(true, "runBinNode error: unknown tokenType value \"" + tokenTypeOperatorValue);
        }
    
    // raiseError(true, "runBinNode error: function was not finished for some reason");
    printf("runBinNode error: function was not finished for some reason");
    return -1;
}

int runExprNode(ExprNode* node) {
    if (node->type == EXPR_NUMBER) {
        return runNumberNode(node->data.numberNode);
    } else if (node->type == EXPR_BINAR) {
        return runBinNode(node->data.binNode);
    }

    raiseError(true, "runExprNode error: function was not finished for some reason");
    return -1;
}