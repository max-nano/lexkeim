#ifndef LEXKEIM_PARSER_H
#define LEXKEIM_PARSER_H

#include "token.h"
#include "ast.h"


/*
 * Parses an EOF-terminated token-stream and constructs an abstract syntax tree (AST).
 *
 * IF success: returns a pointer to the root node of the AST.
 * The caller is responsible for freeing the AST using free_ast().
 *
 * IF failure: frees all partially constructed AST nodes and returns NULL.
 */
ASTNode *parse(Token *tokens);

#endif