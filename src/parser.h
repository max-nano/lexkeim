#ifndef LEXKEIM_PARSER_H
#define LEXKEIM_PARSER_H

#include "token.h"
#include "ast.h"

ASTNode *parse(Token *tokens);

#endif