/* #TODO:
    - unary operators
    - Unary minus handling in parser
    - Limiting the recursion depth
    - Support full signed integer range (INT_MIN edge case)
    - print()
*/


#include <stdio.h>
#include <stdlib.h>

#include "lexer.h"
#include "token.h"
#include "parser.h"
#include "ast.h"

/*
    #TODO
    at a later stage:
    implement a command-line option '--version':
    for example: .\lexkeimc.exe --version
*/
//#define LEXKEIM_VERSION 1



int main(void)
{
    char source[] = "1 + (2 * (3 + 4))";
    size_t token_capacity = 5;

    Token *tokens = malloc(token_capacity * sizeof(Token));
    if (tokens == NULL)
    {
        fprintf(stderr, "ERROR: Memory allocation failed.\n");
        return 1;
    }
    size_t token_count = 0;


    int result = tokenize(source, &tokens, &token_count, &token_capacity);
    printf("result: %d\n", result);

    if (result != 0)
    {
        free(tokens);
        return result;
    }

    printf("Token count: %zu\n", token_count);
    printf("Token capacity: %zu\n", token_capacity);

    for (size_t i = 0; i < token_count; i++)
    {
        printf("Token[%zu]: Type = %s, Value = %d\n", i, token_type_to_string(tokens[i].type), tokens[i].value);
    }


    ASTNode *root = parse(tokens);
    if (root == NULL)
    {
        fprintf(stderr, "ERROR: Parsing failed.\n");
        free(tokens);
        return 1;
    }

    free(tokens);
    printf("AST created successfully.\n");

    print_ast(root, 0);
    free_ast(root);

    return 0;
}