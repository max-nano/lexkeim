#include "parser.h"
#include "token.h"
#include "ast.h"

#include <stdbool.h>
#include <stddef.h>

static ASTNode *parse_expression(Token **pptr);

/*
    Extended Backus-Naur Form (EBNF):

    <expression> ::= <term> { ("+" | "-") <term> }
    <term>       ::= <factor> { ("*" | "/") <factor> }
    <factor>     ::= NUMBER | "(" <expression> ")"

    parse_expression()
    parse_term()
    parse_factor()
*/

static void advance_token(Token **pptr)
{
    if ((*pptr)->type != TOKEN_EOF)
    {
        (*pptr)++;
    }
}

static bool check_token(const Token *ptr, TokenType expected_type)
{
    return (ptr->type == expected_type);
}

static bool match_token(Token **pptr, TokenType expected_type)
{
    if (check_token(*pptr, expected_type))
    {
        advance_token(pptr);
        return true;
    }
    else return false;
}



static ASTNode *parse_factor(Token **pptr)
{
    if (check_token(*pptr, TOKEN_NUMBER))
    {
        int value = (*pptr)->value;
        advance_token(pptr);

        return (create_number_node(value));
    }

    if (match_token(pptr, TOKEN_OPENING_PARENTHESIS))
    {
        ASTNode *node = parse_expression(pptr);

        if (node == NULL) return NULL;

        if (match_token(pptr, TOKEN_CLOSING_PARENTHESIS) == false)
        {
            free_ast(node);
            return NULL;
        }

        return node;
    }

    return NULL;
}

// #TODO: need to refactor parse_term() and parse_expression(). Maybe as function pointers.
static ASTNode *parse_term(Token **pptr)
{
    ASTNode *left = parse_factor(pptr);
    if (left == NULL) return NULL;

    while (check_token(*pptr, TOKEN_MULTIPLY) || check_token(*pptr, TOKEN_DIVIDE))
    {
        TokenType operator_type = (*pptr)->type;
        advance_token(pptr);

        ASTNode *right = parse_factor(pptr);
        if (right == NULL)
        {
            free_ast(left);
            return NULL;
        }

        ASTNode *node = create_binary_operator_node(operator_type, left, right);
        if (node == NULL)
        {
            free_ast(left);
            free_ast(right);
            return NULL;
        }
        left = node;
    }

    return left;
}

static ASTNode *parse_expression(Token **pptr)
{
    ASTNode *left = parse_term(pptr);
    if (left == NULL) return NULL;

    while (check_token(*pptr, TOKEN_PLUS) || check_token(*pptr, TOKEN_MINUS))
    {
        TokenType operator_type = (*pptr)->type;
        advance_token(pptr);

        ASTNode *right = parse_term(pptr);
        if (right == NULL)
        {
            free_ast(left);
            return NULL;
        }

        ASTNode *node = create_binary_operator_node(operator_type, left, right);
        if (node == NULL)
        {
            free_ast(left);
            free_ast(right);
            return NULL;
        }
        left = node;
    }

    return left;
}



ASTNode *parse(Token *tokens)
{
    Token *ptr = tokens;

    ASTNode *root = parse_expression(&ptr);
    if (root == NULL) return NULL;

    if (check_token(ptr, TOKEN_EOF) == false)
    {
        free_ast(root);
        return NULL;
    }

    return root;
}