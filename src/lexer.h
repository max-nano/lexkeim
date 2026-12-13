#ifndef LEXKEIM_LEXER_H
#define LEXKEIM_LEXER_H

#include "token.h"

#include <stddef.h>

int tokenize(char *source, Token **ptokens, size_t *token_count, size_t *token_capacity);

#endif
