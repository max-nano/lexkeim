#ifndef LEXKEIM_LEXER_H
#define LEXKEIM_LEXER_H

#include <stddef.h>
#include "token.h"

int tokenize(char *source, Token **ptokens, size_t *token_count, size_t *token_capacity);

#endif
