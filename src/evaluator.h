#ifndef LEXKEIM_EVALUATOR_H
#define LEXKEIM_EVALUATOR_H

#include "ast.h"


/*
 * Recursively evaluates an AST using signed integer arithmetic.
 *
 * IF success: stores the calculated value in *result and returns 0.
 *
 * IF failure: returns 1 without writing to the output parameter.
 *
 * Detects:
 * - invalid arguments
 * - integer overflow
 * - division by zero
 * - unknown operators
 * - unknown AST node types
 *
 * The AST is neither modified nor freed.
 */
int evaluate_ast(const ASTNode *node, int *result);

#endif