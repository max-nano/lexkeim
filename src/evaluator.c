/* #TODO:
    - Implement a static type system.
    - Support fixed-width signed and unsigned integer types.
    - Define overflow behavior for each integer type.
    - Implement type checking and type conversions.
*/

#include "evaluator.h"
#include "ast.h"
#include "token.h"

#include <stdio.h>
#include <stddef.h>
#include <limits.h>


int evaluate_ast(const ASTNode *node, int *result)
{
    if (node == NULL || result == NULL)
    {
        fprintf(stderr, "ERROR: Invalid evaluator argument.\n");

        return 1;
    }

    if (node->type == AST_NUMBER)
    {
        *result = node->value;

        return 0;
    }
    
    if (node->type == AST_BINARY_OPERATOR)
    {
        int left_value = 0;
        int right_value = 0;

        if (evaluate_ast(node->left, &left_value) != 0) return 1;
        if (evaluate_ast(node->right, &right_value) != 0) return 1;


        if (node->operator_type == TOKEN_PLUS)
        {
            // Prevent signed integer overflow before addition.
            if ((right_value > 0 && left_value > (INT_MAX - right_value)) ||
                (right_value < 0 && left_value < (INT_MIN - right_value)))
            {
                fprintf(stderr, "ERROR: Integer overflow.\n");
                return 1;
            }

            *result = left_value + right_value;

            return 0;
        }
        

        else if (node->operator_type == TOKEN_MINUS)
        {
            // Prevent signed integer overflow before subtraction.
            if ((right_value < 0 && left_value > (INT_MAX + right_value)) ||
                (right_value > 0 && left_value < (INT_MIN + right_value)))
            {
                fprintf(stderr, "ERROR: Integer overflow.\n");
                return 1;
            }

            *result = left_value - right_value;

            return 0;
        }

        else if (node->operator_type == TOKEN_MULTIPLY)
        {
                // positive * positive: check the upper bound.
            if ((left_value > 0 && right_value > 0 && left_value > (INT_MAX / right_value)) ||

                // positive * negative: check the lower bound.
                (left_value > 0 && right_value < 0 && right_value < (INT_MIN / left_value)) ||

                // negative * positive: check the lower bound.
                (left_value < 0 && right_value > 0 && left_value < (INT_MIN / right_value)) ||

                // negative * negative: check the upper bound.
                (left_value < 0 && right_value < 0 && left_value < (INT_MAX / right_value)))
            {
                fprintf(stderr, "ERROR: Integer overflow.\n");
                return 1;
            }

            *result = left_value * right_value;

            return 0;
        }

        else if (node->operator_type == TOKEN_DIVIDE)
        {
            // Prevent integer division by zero.
            if (right_value == 0)
            {
                fprintf(stderr, "ERROR: Division by zero.\n");

                return 1;
            }

            // Prevent signed integer overflow when dividing INT_MIN by -1, because (INT_MIN / -1) > INT_MAX.
            else if (left_value == INT_MIN && right_value == -1)
            {
                fprintf(stderr, "ERROR: Integer overflow.\n");

                return 1;
            }
            
            *result = left_value / right_value;

            return 0;
        }

        else
        {
            fprintf(stderr, "ERROR: Unknown binary operator.\n");

            return 1;
        }
    }

    fprintf(stderr, "ERROR: Unknown AST node type.\n");

    return 1;
}