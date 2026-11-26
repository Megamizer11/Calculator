#pragma once

#include "Lexer.h"

// typedef struct {} BaseNode;

// typedef struct ExprNode ExprNode;

union ExprNode;

typedef struct NumberNode {
    Token number;
} NumberNode;

typedef struct BinNode {
    union ExprNode* left;
    union ExprNode* right;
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

typedef union ExprNode {
    ExprType type;
    ExprNodeData data;
} ExprNode;