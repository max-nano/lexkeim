#include "token.h"

const char *token_type_to_string(TokenType type)
{
    if (type == TOKEN_NUMBER) return "TOKEN_NUMBER";
    else if (type == TOKEN_PLUS) return "TOKEN_PLUS";
    else if (type == TOKEN_MINUS) return "TOKEN_MINUS";
    else if (type == TOKEN_MULTIPLY) return "TOKEN_MULTIPLY";
    else if (type == TOKEN_DIVIDE) return "TOKEN_DIVIDE";
    else if (type == TOKEN_OPENING_PARENTHESIS) return "TOKEN_OPENING_PARENTHESIS";
    else if (type == TOKEN_CLOSING_PARENTHESIS) return "TOKEN_CLOSING_PARENTHESIS";
    else if (type == TOKEN_EOF) return "TOKEN_EOF";
    else if (type == TOKEN_INVALID) return "TOKEN_INVALID";
    else return "TOKEN_UNKNOWN";
}
