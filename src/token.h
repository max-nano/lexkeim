#ifndef LEXKEIM_TOKEN_H
#define LEXKEIM_TOKEN_H

enum TokenType
{
    TOKEN_NUMBER,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MULTIPLY,
    TOKEN_DIVIDE,
    TOKEN_OPENING_PARENTHESIS,
    TOKEN_CLOSING_PARENTHESIS,
    TOKEN_EOF,
    TOKEN_INVALID
};
typedef enum TokenType TokenType;

struct Token
{
    TokenType type;
    int value;
};
typedef struct Token Token;


/*
 * Returns the string representation of a token type.
 * Returns "TOKEN_UNKNOWN" for unrecognized token types.
 *
 * The returned string has static storage duration.
 * The caller must not modify or free it.
 */
const char *token_type_to_string(TokenType type);

#endif