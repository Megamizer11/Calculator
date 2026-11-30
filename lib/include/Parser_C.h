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
    // ExprNode* nodes;
    // int nodesLen;
} Parser;

void printNodeExpr(ExprNode* node, int indent);

void printNodeNum(NumberNode* node, int indent) {
    for (int i = 0; i < indent; i++) printf(" ");
    if (node == NULL) { printf("NUMBER NODE IS NULL POINTER"); exit(EXIT_FAILURE); }
    printf("NUMBER: \"%s\"\n", node->number.literal);
}

void printNodeBin(BinNode* node, int indent) {
    for (int i = 0; i < indent; i++) printf(" ");
    if (node == NULL) { printf("BINAR NODE IS NULL POINTER"); exit(EXIT_FAILURE); }
    // printf("ND %d", node->oper.pos);
    printf("BINAR: \"%s\"\n", node->oper.literal);

    
    if (node->left->type == EXPR_NUMBER) {
        printNodeNum(node->left->data.numberNode, indent + 2);
    } else {
        printNodeBin(node->left->data.binNode, indent + 2);
    }

    if (node->right->type == EXPR_NUMBER) {
        printNodeNum(node->right->data.numberNode, indent + 2);
    } else {
        printNodeBin(node->right->data.binNode, indent + 2);
    }
    // printNodeExpr(node->left, indent + 2);
    // printNodeExpr(node->right, indent + 2);
}

void printNodeExpr(ExprNode* node, int indent) {
    for (int i = 0; i < indent; i++) printf(" ");
    if (node == NULL) { printf("EXPR NODE IS NULL POINTER"); exit(EXIT_FAILURE); }
    if (node->type == EXPR_NUMBER) {
        printf("EXPR_NUMBER:\n");
        printNodeNum(node->data.numberNode, indent);
    } else {
        printf("EXPR_BINAR:\n");
        printNodeBin(node->data.binNode, indent);
    }
    
}

// Token match(Token tokens[], int tokensLen, ExprNode required) {
//     for (int i = 0; i < tokensLen; i++) {
        
//     }
// }

// void validatePos(Parser* parser) {
//     size_t realTokensLen = sizeof(parser->tokens) / sizeof(parser->tokens[0]);
//     if (parser->pos >= realTokensLen) {
//         printf("Parser position error: position (%d) >= real tokens length (%d), (computed tokens length = %d)", parser->pos, realTokensLen, parser->tokensLen);
//         exit(EXIT_FAILURE);
//     }
// }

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

// Абсолютная халтура, но если делать переменное число аргументов, то это будет очень небезопасно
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

// ExprNode* parseMultDiv(Parser* parser) {
//     validatePos(parser);
//     // Token* curToken = &parser->tokens[parser->pos];
//     Token* matchedToken = match(parser, NUMBER);
// }

// ExprNode* parsePlusMinus(Parser* parser) {
//     validatePos(parser);
//     // Token* curToken = &parser->tokens[parser->pos];
//     ExprNode* matchedLeft = (ExprNode*)malloc(sizeof(ExprNode));
//     matchedLeft->type = EXPR_NUMBER;
//     matchedLeft->data.numberNode = parseNumber(parser);
//     ExprNode* matchedRight = (ExprNode*)malloc(sizeof(ExprNode));
//     Token* oper = match(parser, PLUS);
//     while (oper) {
//         matchedRight->type = EXPR_NUMBER;
//         matchedRight->data.numberNode = parseNumber(parser);

//         ExprNode* bufferedLeft = (ExprNode*)malloc(sizeof(ExprNode));
//         *bufferedLeft = *matchedLeft;
//         ExprNode* bufferedRight = (ExprNode*)malloc(sizeof(ExprNode));
//         *bufferedRight = *matchedRight;
//         // bufferedLeft->type = EXPR_NUMBER;
//         // bufferedLeft->data.numberNode = (NumberNode*)malloc(sizeof(NumberNode));
//         // ExprNode bufferedLeft;
//         // bufferedLeft.type = EXPR_NUMBER;
//         // bufferedLeft.data.numberNode = (NumberNode*)malloc(sizeof(NumberNode));
//         // ExprNode* bufferedLeftPtr = 

//         // matchedRight->type = EXPR_NUMBER;
//         // printf("BUFF_NODE: %d, %d, req: %d\n", matchedRight->type, bufferedLeft->type, EXPR_NUMBER);
//         BinNode newBinNode = {bufferedLeft, bufferedRight, *oper};
//         // newBinNode.left->type = bufferedLeft->type;
//         // newBinNode.right->type = bufferedRight->type;
//         matchedLeft->type = EXPR_BINAR;
//         matchedLeft->data.binNode = (BinNode*)malloc(sizeof(BinNode));
//         *(matchedLeft->data.binNode) = newBinNode;
//         matchedLeft->data.binNode->left->type = bufferedLeft->type;

//         oper = match(parser, PLUS);
//         // printf("MATCHED: %p\n", oper);
//     }
//     return matchedLeft;
// }

// ExprNode* parsePlusMinus(Parser* parser) {
//     validatePos(parser);
//     ExprNode* left = (ExprNode*)malloc(sizeof(ExprNode));
//     left->type = EXPR_NUMBER;
//     left->data.numberNode = parseNumber(parser);
//     ExprNode* right;
//     Token* oper = match(parser, PLUS);
//     while (oper) {
//         right = (ExprNode*)malloc(sizeof(ExprNode));
//         right->type = EXPR_NUMBER;
//         right->data.numberNode = parseNumber(parser);

//         ExprNode* bufferedLeft = (ExprNode*)malloc(sizeof(ExprNode));
//         *bufferedLeft = *left;
//         // ExprNode* bufferedRight = (ExprNode*)malloc(sizeof(ExprNode));
//         // *bufferedRight = *right;

//         BinNode newBinNode = {bufferedLeft, right, *oper};
//         left->type = EXPR_BINAR;
//         left->data.binNode = (BinNode*)malloc(sizeof(BinNode));
//         *(left->data.binNode) = newBinNode;
//         left->data.binNode->left->type = bufferedLeft->type;

//         oper = match(parser, PLUS);
//     }
//     return left;
// }

// ExprNode* parsePlusMinus(Parser* parser) {
//     validatePos(parser);
//     ExprNode* left = (ExprNode*)malloc(sizeof(ExprNode));
//     left->type = EXPR_NUMBER;
//     left->data.numberNode = parseNumber(parser);
//     Token* oper = match(parser, PLUS);
//     while (oper) {
//         ExprNode* right = (ExprNode*)malloc(sizeof(ExprNode));
//         right->type = EXPR_NUMBER;
//         right->data.numberNode = parseNumber(parser);

//         ExprNode* bufferedLeft = (ExprNode*)malloc(sizeof(ExprNode));
//         *bufferedLeft = *left;

//         BinNode newLeft = {bufferedLeft, right, *oper};

//         left->type = EXPR_BINAR;
//         left->data.binNode = (BinNode*)malloc(sizeof(BinNode));
//         *(left->data.binNode) = newLeft;

//         oper = match(parser, PLUS);
//     }
//     return left;
// }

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
    ExprNode* left = (ExprNode*)malloc(sizeof(ExprNode));
    left = parseMultDiv(parser);
    Token* oper = match2(parser, PLUS, MINUS);
    while (oper) {
        ExprNode* right = (ExprNode*)malloc(sizeof(ExprNode));
        right = parseMultDiv(parser);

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

// ExprNode* parsePlusMinus2(Parser* parser) {
//     validatePos(parser);
    
//     ExprNode* left = (ExprNode*)malloc(sizeof(ExprNode));
//     left->type = EXPR_NUMBER;
//     left->data.numberNode = parseNumber(parser);

//     Token* oper = match(parser, PLUS);
//     while (oper) {
//         ExprNode* right = (ExprNode*)malloc(sizeof(ExprNode));
//         right->type = EXPR_NUMBER;
//         right->data.numberNode = parseNumber(parser);

//         ExprNode* newLeft = (ExprNode*)malloc(sizeof(ExprNode));
//         newLeft->type = EXPR_BINAR;
//         newLeft->data.binNode = (BinNode*)malloc(sizeof(BinNode));
        
//         newLeft->data.binNode->left = left;   // Просто передаем старый указатель
//         newLeft->data.binNode->right = right; // И новый правый указатель
//         newLeft->data.binNode->oper = *oper;    // (уточните имя поля токена в вашей структуре)

//         left = newLeft; // Теперь корень поддерева — это новый бинарный узел
//         oper = match(parser, PLUS);
//     }
    
//     return left;
// }

void parse(Token tokens[], int tokensLen, ExprNode** outputNodes) {
    ExprNode rootNode;
    Parser parser = {tokens, tokensLen, 0, rootNode};
    *outputNodes = parsePlusMinus(&parser);
    // Token* tokenPtr;
    // for (int i = 0; i < tokensLen; i++) {
    //     tokenPtr = &tokens[i];
    // }
}