#pragma once

#include <stdio.h>

#include "utils.h"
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
    const char* text;
} Parser;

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

// char* getTooltipRequireText(Parser* parser) {
//     int pos = parser->pos;
//     char* tooltip = (char*)malloc(strlen(parser->text) + 1);
//     strcpy(tooltip, parser->text);
//     // char* tooltip = malloc(15);
//     int curTokenLen = strlen(getCurToken(parser)->literal);
//     concatenate(&tooltip, "\n");
//     concatenate(&tooltip, repeatedString(pos, ' '));
//     concatenate(&tooltip, repeatedString(curTokenLen, '^'));
//     concatenate(&tooltip, "\n");
//     // char* extraStr = repeatedString(pos, ' ');
//     // char* temp = realloc(tooltip, size(tooltip) + strlen(extraStr));
//     // ASSERT_NON_NULL(temp)
//     // tooltip = strcat(tooltip, repeatedString(pos, ' '));
//     // tooltip = strcat(tooltip, "^");
//     return tooltip;
// }

char* getTooltipRequireText(Parser* parser) {
    int pos = parser->pos;
    char* tooltip = (char*)malloc(13);
    strcpy(tooltip, "Error here: ");
    int curTokenLen = strlen(getCurToken(parser)->literal);
    concatenate(&tooltip, parser->text);
    concatenate(&tooltip, "\n");
    concatenate(&tooltip, repeatedString(pos + 12, ' '));
    concatenate(&tooltip, repeatedString(curTokenLen, '^'));
    concatenate(&tooltip, "\n");
    return tooltip;
}

Token* require(Parser* parser, TokenTypeEnum required) {
    RAISE_ERROR(parser->pos >= parser->tokensLen, "Parser error: out of the tokens, Required token \"%s\"", _TokenTypes[required])
    Token* curToken = match(parser, required);
    if (curToken && curToken->tokenType.type == required)
        return curToken;
    // raiseError(true, strcat("Required token ", _TokenTypes[required]))
    char* tooltip = getTooltipRequireText(parser);
    printf("%s", tooltip);
    RAISE_ERROR(true, "Required token \"%s\" at: %d", _TokenTypes[required], parser->pos);
}

ExprNode* createNumberNode() {
    ExprNode* num = (ExprNode*)malloc(sizeof(ExprNode));
    num->type = EXPR_NUMBER;
    return num;
}

ExprNode* createBinNode() {
    ExprNode* bin = (ExprNode*)malloc(sizeof(ExprNode));
    bin->type = EXPR_BINAR;
    bin->data.binNode = (BinNode*)malloc(sizeof(BinNode));
    return bin;
}


ExprNode* parseExpression(Parser* parser);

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

ExprNode* parseParentheses(Parser* parser) {
    Token* oppar = match(parser, OPPAR);
    if (oppar) {
        ExprNode* exprNode = parseExpression(parser);
        require(parser, CLPAR);
        ASSERT_NON_NULL(exprNode)
        return exprNode;
    }
    ExprNode* num = createNumberNode();
    num->data.numberNode = parseNumber(parser);
    return num;
}

ExprNode* parseMultDiv(Parser* parser) {
    validatePos(parser);
    ExprNode* left = parseParentheses(parser);
    Token* oper = match2(parser, MULT, DIVIDE);
    while (oper) {
        ExprNode* right = parseParentheses(parser);

        ExprNode* newLeft = createBinNode();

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

        ExprNode* newLeft = createBinNode();

        newLeft->data.binNode->left = left;
        newLeft->data.binNode->right = right;
        newLeft->data.binNode->oper = *oper;

        left = newLeft;

        oper = match2(parser, PLUS, MINUS);
    }
    return left;
}

ExprNode* parseExpression(Parser* parser) {
    return parsePlusMinus(parser);
}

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

void parse(Token tokens[], int tokensLen, ExprNode** outputNodes, const char* text) {
    ExprNode rootNode;
    Parser parser = {tokens, tokensLen, 0, rootNode, text};
    *outputNodes = parsePlusMinus(&parser);
    if (parser.pos != tokensLen)
        RAISE_ERROR(true, "Parser error: end of expression expected but \"%s\" was given", getCurToken(&parser)->literal)
}