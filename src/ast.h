/* #TODO:
    not every node requires all of its members
    design data structures to be more memory efficient
*/

#ifndef LEXKEIM_AST_H
#define LEXKEIM_AST_H

#include "token.h"

enum ASTNodeType
{
    AST_NUMBER,
    AST_BINARY_OPERATOR
};
typedef enum ASTNodeType ASTNodeType;


struct ASTNode
{
    ASTNodeType type;
    int value;
    TokenType operator_type;
    struct ASTNode *left;
    struct ASTNode *right;
};
typedef struct ASTNode ASTNode;


ASTNode *create_number_node(int value);

ASTNode *create_binary_operator_node(TokenType operator_type, ASTNode *left, ASTNode *right);

void free_ast(ASTNode *node);

void print_ast(const ASTNode *node, int depth);

#endif