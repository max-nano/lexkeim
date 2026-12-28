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


/*
 * Creates a dynamically allocated AST number node containing the specified integer value.
 *
 * IF success: returns a pointer to the new node.
 * The caller is responsible for freeing it using free_ast().
 *
 * IF failure: returns NULL.
 */
ASTNode *create_number_node(int value);


/*
 * Creates a dynamically allocated binary operator node with the specified operator and child nodes.
 *
 * The child nodes must be valid, independently owned AST subtrees.
 *
 * IF success: returns a pointer to the new node and takes ownership of both child nodes.
 * The caller is responsible for freeing the entire subtree using free_ast().
 *
 * IF failure: returns NULL without freeing the child nodes.
 * The caller retains ownership of both child nodes.
 */
ASTNode *create_binary_operator_node(TokenType operator_type, ASTNode *left, ASTNode *right);



/*
 * Recursively frees an AST and all its child nodes using postorder traversal (left -> right -> root).
 *
 * Passing NULL is allowed and has no effect.
 *
 * After this function returns, the freed nodes must no longer be accessed.
 * 
 * The caller's pointer is not automatically set to NULL.
 */
void free_ast(ASTNode *node);


/*
 * Recursively prints an AST to standard output using preorder traversal (root -> left -> right).
 *
 * The depth parameter determines the indentation level.
 * Pass 0 when printing the entire AST from its root.
 *
 * Passing NULL is allowed and produces no output.
 *
 * The AST is neither modified nor freed.
 */
void print_ast(const ASTNode *node, int depth);

#endif