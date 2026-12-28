// TODO: Improve const correctness in the lexer

#include "lexer.h"

#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include <limits.h>
#include <stdlib.h>
#include <stdint.h>

static bool is_digit(char character)
{
    return (character >= '0' && character <= '9');
}

static int read_number(const char **pptr, int *result_number)
{
    int number = 0;

    while (is_digit(**pptr))
    {
        int digit = **pptr - '0';

        if (number > (INT_MAX - digit) / 10)
        {
            fprintf(stderr, "ERROR: Integer overflow.\n");
            return 1;
        }

        number = number * 10 + digit;

        (*pptr)++;
    }

    *result_number = number;

    return 0;
}

static bool is_whitespace(char character)
{
    return (
        character == ' ' ||
        character == '\t' ||
        character == '\n' ||
        character == '\r' ||
        character == '\v' ||
        character == '\f'
    );
}

static void skip_whitespace(const char **pptr)
{
    while (is_whitespace(**pptr))
    {
        (*pptr)++;
    }
}

static int append_token(Token **ptokens, size_t *token_count, size_t *token_capacity, Token token)
{
    if (*token_count >= *token_capacity)
    {
        if (*token_capacity > (SIZE_MAX / 2))
        {
            fprintf(stderr, "ERROR: Capacity overflow.\n");
            return 1;
        }

        size_t new_capacity = *token_capacity * 2;

        if (new_capacity > (SIZE_MAX / sizeof(Token)))
        {
            fprintf(stderr, "ERROR: Allocation size overflow.\n");
            return 1;
        }

        Token *temp = realloc(*ptokens, new_capacity * sizeof(Token));

        if (temp == NULL)
        {
            fprintf(stderr, "ERROR: Memory reallocation failed.\n");
            return 1;
        }
        *ptokens = temp;
        *token_capacity = new_capacity;
    }
    (*ptokens)[*token_count] = token;
    (*token_count)++;

    return 0;
}

static TokenType get_operator_type(char character)
{
    if (character == '+') return TOKEN_PLUS;
    else if (character == '-') return TOKEN_MINUS;
    else if (character == '*') return TOKEN_MULTIPLY;
    else if (character == '/') return TOKEN_DIVIDE;
    else return TOKEN_INVALID;
}

static bool is_operator(char character)
{
    return (get_operator_type(character) != TOKEN_INVALID);
}

static TokenType get_delimiter_type(char character)
{
    if (character == '(') return TOKEN_OPENING_PARENTHESIS;
    else if (character == ')') return TOKEN_CLOSING_PARENTHESIS;
    else return TOKEN_INVALID;
}

static bool is_delimiter(char character)
{
    return (get_delimiter_type(character) != TOKEN_INVALID);
}




int tokenize(const char *source, Token **ptokens, size_t *token_count, size_t *token_capacity)
{
    const char *ptr = source;

    while (*ptr != '\0')
    {
        if (is_digit(*ptr))
        {
            int number_value = 0;

            if (read_number(&ptr, &number_value) != 0) return 1;

            Token token = {
                .type = TOKEN_NUMBER,
                .value =  number_value
            };

            if (append_token(ptokens, token_count, token_capacity, token) != 0) return 1;
        }

        else if (is_operator(*ptr))
        {
            Token token = {
                .type = get_operator_type(*ptr),
                .value = 0
            };

            if (append_token(ptokens, token_count, token_capacity, token) != 0) return 1;
            ptr++;
        }

        else if (is_delimiter(*ptr))
        {
            Token token = {
                .type = get_delimiter_type(*ptr),
                .value = 0
            };

            if (append_token(ptokens, token_count, token_capacity, token) != 0) return 1;
            ptr++;
        }

        else if (is_whitespace(*ptr))
        {
            skip_whitespace(&ptr);
        }
        
        else
        {
            ptrdiff_t position = ptr - source;
            fprintf(stderr, "ERROR: Unknown character '%c' at position %td.\n", *ptr, position);

            return 1;
        }
    }
    Token token = {
        .type = TOKEN_EOF,
        .value = 0
    };

    if (append_token(ptokens, token_count, token_capacity, token) != 0) return 1;

    return 0;
}