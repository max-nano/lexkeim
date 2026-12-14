#include "parser.h"
#include "token.h"

#include <stdbool.h>

static bool parse_expression(Token **pptr);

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



static bool parse_factor(Token **pptr)
{
    if (match_token(pptr, TOKEN_NUMBER)) return true;

    if (match_token(pptr, TOKEN_OPENING_PARENTHESIS))
    {
        if (!parse_expression(pptr)) return false;

        return (match_token(pptr, TOKEN_CLOSING_PARENTHESIS));
    }

    return false;
}

static bool parse_term(Token **pptr)
{
    if (!parse_factor(pptr)) return false;

    while (match_token(pptr, TOKEN_MULTIPLY) || match_token(pptr, TOKEN_DIVIDE))
    {
        if (!parse_factor(pptr)) return false;
    }

    return true;
}

static bool parse_expression(Token **pptr)
{
    if (!parse_term(pptr)) return false;

    while (match_token(pptr, TOKEN_PLUS) || match_token(pptr, TOKEN_MINUS))
    {
        if (!parse_term(pptr)) return false;
    }

    return true;
}



bool parse(Token *tokens)
{
    Token *ptr = tokens;

    if (!parse_expression(&ptr)) return false;

    return check_token(ptr, TOKEN_EOF);
}