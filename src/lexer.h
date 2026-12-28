#ifndef LEXKEIM_LEXER_H
#define LEXKEIM_LEXER_H

#include "token.h"

#include <stddef.h>


/*
 * Converts a null-terminated source string into a sequence of tokens.
 *
 * The token buffer must be dynamically allocated with a positive capacity.
 * The token count must initially be zero.
 *
 * Automatically expands the token buffer when necessary and updates the token pointer, count, capacity.
 *
 * Returns 0 on success or 1 on failure.
 * IF success: The token sequence ends with TOKEN_EOF.
 * IF failure: The buffer may contain partially generated tokens.
 * 
 * The source string is not modified.
 *
 * The caller remains responsible for freeing the token buffer using free(), regardless of whether tokenization succeeds or fails.
 */
int tokenize(const char *source, Token **ptokens, size_t *token_count, size_t *token_capacity);

#endif