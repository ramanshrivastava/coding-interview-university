/**
 * main.c - Mini-CPython Main Program
 *
 * Phase 1.1: Simple tokenizer demo
 *
 * This file demonstrates the tokenizer by reading input and
 * displaying the token stream.
 *
 * Future phases will add:
 * - Parser (Phase 2)
 * - Compiler (Phase 3)
 * - VM execution (Phase 4)
 * - Full REPL (Phase 6)
 */

#include <stdio.h>
#include <stdlib.h>
#include "tokenizer.h"

/**
 * print_token - Print a token in a readable format
 */
void print_token(Token *token) {
    printf("%-15s", token_type_name(token->type));

    if (token->value) {
        printf("  '%s'", token->value);
    }

    printf("  (line %d, col %d)\n", token->line, token->column);
}

/**
 * tokenize_and_print - Tokenize input and print all tokens
 */
void tokenize_and_print(const char *input) {
    printf("Input:\n%s\n", input);
    printf("\n");
    printf("Tokens:\n");
    printf("%-15s  %-20s  %s\n", "TYPE", "VALUE", "POSITION");
    printf("%-15s  %-20s  %s\n", "----", "-----", "--------");

    Tokenizer *tokenizer = tokenizer_init(input);
    if (!tokenizer) {
        fprintf(stderr, "Error: Could not initialize tokenizer\n");
        return;
    }

    Token *token;
    do {
        token = tokenizer_next_token(tokenizer);
        if (!token) {
            fprintf(stderr, "Error: Failed to get next token\n");
            break;
        }

        print_token(token);

        TokenType type = token->type;
        token_free(token);

        if (type == TOK_EOF || type == TOK_ERROR) {
            break;
        }
    } while (1);

    tokenizer_free(tokenizer);
}

int main(int argc, char *argv[]) {
    printf("Mini-CPython Tokenizer (Phase 1.1)\n");
    printf("===================================\n\n");

    if (argc > 1) {
        // TODO: Read from file (Phase 1.2)
        printf("File input not yet supported (Phase 1.2)\n");
        printf("For now, using demo input.\n\n");
    }

    // Demo: Simple arithmetic expression
    const char *demo1 = "x = 1 + 2 * 3\n";
    tokenize_and_print(demo1);

    printf("\n\n");

    // Demo: Multiple statements
    const char *demo2 =
        "x = 10\n"
        "y = 20\n"
        "result = x + y\n";
    tokenize_and_print(demo2);

    printf("\n\n");

    // Demo: With keywords
    const char *demo3 =
        "if x > 5:\n"
        "    print x\n";
    tokenize_and_print(demo3);

    printf("\n");
    printf("✓ Tokenizer Phase 1.1 Complete!\n");
    printf("\nNext: Implement INDENT/DEDENT tracking (Phase 1.3)\n");

    return 0;
}
