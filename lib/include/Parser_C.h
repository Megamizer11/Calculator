#pragma once

#include <stdio.h>

#include "Lexer_C.h"

// #define VALIDATE_POS char* errorMsg = validatePos(parser); if (errorMsg)

struct ExprNode;

typedef struct NumberNode {
    Token number;
} NumberNode;

typedef struct BinNode {
    struct ExprNode* left;
    struct ExprNode* right;
    Token oper;
} BinNode;

typedef enum {
    EXPR_NUMBER,
    EXPR_BINAR
} ExprType;

typedef union ExprNodeData {
    NumberNode* numberNode;
    BinNode* binNode;
} ExprNodeData;

typedef struct ExprNode {
    ExprType type;
    ExprNodeData data;
} ExprNode;

typedef struct Parser {
    Token* tokens;
    int tokensLen;
    int pos;
    ExprNode rootNode;
} Parser;

// void printNodeExpr(ExprNode* node, int indent);

// void _printNodeNum(NumberNode* node, int indent) {
//     for (int i = 0; i < indent; i++) printf(" ");
//     if (node == NULL) { printf("NUMBER NODE IS NULL POINTER"); exit(EXIT_FAILURE); }
//     printf("NUMBER: \"%s\"\n", node->number.literal);
// }

// void _printNodeBin(BinNode* node, int indent) {
//     for (int i = 0; i < indent; i++) printf(" ");
//     if (node == NULL) { printf("BINAR NODE IS NULL POINTER"); exit(EXIT_FAILURE); }
//     printf("BINAR: \"%s\"\n", node->oper.literal);

    
//     if (node->left->type == EXPR_NUMBER) {
//         _printNodeNum(node->left->data.numberNode, indent + 2);
//     } else {
//         _printNodeBin(node->left->data.binNode, indent + 2);
//     }

//     if (node->right->type == EXPR_NUMBER) {
//         _printNodeNum(node->right->data.numberNode, indent + 2);
//     } else {
//         _printNodeBin(node->right->data.binNode, indent + 2);
//     }
// }

// void printNodeExpr(ExprNode* node, int indent) {
//     for (int i = 0; i < indent; i++) printf(" ");
//     if (node == NULL) { printf("EXPR NODE IS NULL POINTER"); exit(EXIT_FAILURE); }
//     if (node->type == EXPR_NUMBER) {
//         printf("EXPR_NUMBER:\n");
//         _printNodeNum(node->data.numberNode, indent);
//     } else {
//         printf("EXPR_BINAR:\n");
//         _printNodeBin(node->data.binNode, indent);
//     }
    
// }

void printNodeExpr(ExprNode* node, int indent) {
    if (node == NULL) { printf("EXPR NODE IS NULL POINTER"); exit(EXIT_FAILURE); }
    for (int i = 0; i < indent; i++) printf(" ");
    if (node->type == EXPR_NUMBER) {
        if (node == NULL) { printf("NUMBER NODE IS NULL POINTER"); exit(EXIT_FAILURE); }
        printf("NUMBER: \"%s\"\n", node->data.numberNode->number.literal);
    } else {
        if (node == NULL) { printf("BINAR NODE IS NULL POINTER"); exit(EXIT_FAILURE); }
        printf("BINAR: \"%s\"\n", node->data.binNode->oper.literal);
        printNodeExpr(node->data.binNode->left, indent + 2);
        printNodeExpr(node->data.binNode->right, indent + 2);
    }
}

void validatePos(Parser* parser) {
    if (parser->pos >= parser->tokensLen) {
        printf("Parser position error: position (%d) >= tokens length (%d)", parser->pos, parser->tokensLen);
        exit(EXIT_FAILURE);
    }
}

void validateToken(Parser* parser, Token* token) {
    if (token == NULL) {
        printf("Error: Token №%d is null pointer", parser->pos + 1);
        exit(EXIT_FAILURE);
    }
}

Token* getCurToken(Parser* parser) {
    if (parser->pos >= parser->tokensLen)
        return NULL;
    return &parser->tokens[parser->pos];
}

Token* match(Parser* parser, TokenTypeEnum required) {
    if (parser->pos < parser->tokensLen) {
        Token* curToken = getCurToken(parser);
        validateToken(parser, curToken);
        if (curToken->tokenType.type == required) {
            parser->pos++;
            return curToken;
        }
    }
    return NULL;
}

Token* match2(Parser* parser, TokenTypeEnum required, TokenTypeEnum required2) {
    if (parser->pos < parser->tokensLen) {
        Token* curToken = getCurToken(parser);
        validateToken(parser, curToken);
        if (curToken->tokenType.type == required || curToken->tokenType.type == required2) {
            parser->pos++;
            return curToken;
        }
    }
    return NULL;
}

NumberNode* parseNumber(Parser* parser) {
    Token* matchedToken = match(parser, NUMBER);
    if (matchedToken == NULL) {
        printf("parseNumber error, token is null pointer at: %d", parser->pos);
        exit(EXIT_FAILURE);
    }
    NumberNode* numberNode = (NumberNode*)malloc(sizeof(NumberNode));
    numberNode->number = *matchedToken;
    return numberNode;
}

ExprNode* parseMultDiv(Parser* parser) {
    validatePos(parser);
    ExprNode* left = (ExprNode*)malloc(sizeof(ExprNode));
    left->type = EXPR_NUMBER;
    left->data.numberNode = parseNumber(parser);
    Token* oper = match2(parser, MULT, DIVIDE);
    while (oper) {
        ExprNode* right = (ExprNode*)malloc(sizeof(ExprNode));
        right->type = EXPR_NUMBER;
        right->data.numberNode = parseNumber(parser);

        ExprNode* newLeft = (ExprNode*)malloc(sizeof(ExprNode));
        newLeft->type = EXPR_BINAR;
        newLeft->data.binNode = (BinNode*)malloc(sizeof(BinNode));

        newLeft->data.binNode->left = left;
        newLeft->data.binNode->right = right;
        newLeft->data.binNode->oper = *oper;

        left = newLeft;

        oper = match2(parser, MULT, DIVIDE);
    }
    return left;
}

ExprNode* parsePlusMinus(Parser* parser) {
    validatePos(parser);
    ExprNode* left = parseMultDiv(parser);
    Token* oper = match2(parser, PLUS, MINUS);
    while (oper) {
        ExprNode* right = parseMultDiv(parser);

        ExprNode* newLeft = (ExprNode*)malloc(sizeof(ExprNode));
        newLeft->type = EXPR_BINAR;
        newLeft->data.binNode = (BinNode*)malloc(sizeof(BinNode));

        newLeft->data.binNode->left = left;
        newLeft->data.binNode->right = right;
        newLeft->data.binNode->oper = *oper;

        left = newLeft;

        oper = match2(parser, PLUS, MINUS);
    }
    return left;
}

// void _freeNumberNode(NumberNode* node) {
//     if (node == NULL)
//         return;
        
//     free(node);
// }

// void _freeBinNode(BinNode* node) {
//     if (node == NULL)
//         return;

//     if (node->left->type == EXPR_NUMBER) {
//         _freeNumberNode(node->left->data.numberNode);
//     } else {
//         _freeBinNode(node->left->data.binNode);
//     }

//     if (node->right->type == EXPR_NUMBER) {
//         _freeNumberNode(node->right->data.numberNode);
//     } else {
//         _freeBinNode(node->right->data.binNode);
//     }
//     free(node);
// }

// void freeExprNode(ExprNode* node) {
//     if (node == NULL)
//         return;

//     if (node->type == EXPR_NUMBER) {
//         _freeNumberNode(node->data.numberNode);
//     } else {
//         _freeBinNode(node->data.binNode);
//     }
//     free(node);
// }

void freeExprNode(ExprNode* node) {
    if (node == NULL)
        return;

    if (node->type == EXPR_NUMBER) {
        if (node->data.numberNode != NULL)
            free(node->data.numberNode);
    } else {
        if (node->data.binNode != NULL) {
            freeExprNode(node->data.binNode->left);
            freeExprNode(node->data.binNode->right);
            free(node->data.binNode);
        }
    }
    free(node);
}

void parse(Token tokens[], int tokensLen, ExprNode** outputNodes) {
    ExprNode rootNode;
    Parser parser = {tokens, tokensLen, 0, rootNode};
    *outputNodes = parsePlusMinus(&parser);
}