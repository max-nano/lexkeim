#include "ast.h"
#include "token.h"

#include <stdlib.h>
#include <stdio.h>

ASTNode *create_number_node(int value)
{
    ASTNode *node = malloc(sizeof(ASTNode));

    if (node == NULL)
    {
        fprintf(stderr, "ERROR: Memory allocation failed.\n");
        return NULL;
    }

    node->type = AST_NUMBER;
    node->value = value;
    node->operator_type = TOKEN_INVALID;
    node->left = NULL;
    node->right = NULL;

    return node;
}

ASTNode *create_binary_operator_node(TokenType operator_type, ASTNode *left, ASTNode *right)
{
    ASTNode *node = malloc(sizeof(ASTNode));

    if (node == NULL)
    {
        fprintf(stderr, "ERROR: Memory allocation failed.\n");
        return NULL;
    }

    node->type = AST_BINARY_OPERATOR;
    node->value = 0;
    node->operator_type = operator_type;
    node->left = left;
    node->right = right;

    return node;
}

void free_ast(ASTNode *node)
{
    if (node == NULL) return;

    free_ast(node->left);
    free_ast(node->right);

    free(node);
}

void print_ast(const ASTNode *node, int depth)
{
    if (node == NULL) return;


    for (int i = 0; i < depth; i++)
    {
        printf("    ");
    }


    if (node->type == AST_NUMBER)
    {
        printf("NUMBER: %d\n", node->value);
    }
    else if (node->type == AST_BINARY_OPERATOR)
    {
        printf("%s\n", token_type_to_string(node->operator_type));
    }

    print_ast(node->left, depth + 1);
    print_ast(node->right, depth + 1);
}