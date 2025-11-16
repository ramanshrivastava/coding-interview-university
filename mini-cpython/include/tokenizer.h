/**
 * tokenizer.h - Mini-CPython Tokenizer Interface
 *
 * This file defines the tokenizer (lexer) for Mini-CPython.
 * The tokenizer converts source code text into a stream of tokens.
 *
 * Phase 1.1: Basic integer and operator tokens
 *
 * CPython Reference: Parser/lexer/lexer.h, Grammar/Tokens
 *
 * Design Philosophy:
 * - Simple state machine (vs CPython's complex DFA)
 * - ASCII only for now (vs CPython's full Unicode)
 * - Clear, educational code (vs CPython's optimized code)
 */

#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/**
 * Token Types
 *
 * This enum defines all token types recognized by the tokenizer.
 *
 * CPython has ~60 token types (see Grammar/Tokens).
 * Phase 1.1 implements ~15 basic types.
 *
 * Phase 1.1: NAME, NUMBER, NEWLINE, basic operators
 * Phase 1.2: STRING tokens
 * Phase 1.3: INDENT, DEDENT tokens
 * Phase 1.4: Comments, error handling
 */
typedef enum {
    /* End markers */
    TOK_EOF,            // End of file
    TOK_NEWLINE,        // End of logical line (\n)

    /* Identifiers and literals */
    TOK_NAME,           // Identifier (variable, function names)
    TOK_NUMBER,         // Numeric literal (integers for now)
    TOK_STRING,         // String literal (Phase 1.2)

    /* Keywords (Phase 1.2+) */
    TOK_DEF,            // def
    TOK_IF,             // if
    TOK_ELSE,           // else
    TOK_ELIF,           // elif
    TOK_WHILE,          // while
    TOK_FOR,            // for
    TOK_IN,             // in
    TOK_RETURN,         // return
    TOK_PRINT,          // print (treated as keyword for simplicity)

    /* Operators */
    TOK_PLUS,           // +
    TOK_MINUS,          // -
    TOK_STAR,           // *
    TOK_SLASH,          // /
    TOK_PERCENT,        // %
    TOK_EQUAL,          // =
    TOK_EQEQUAL,        // ==
    TOK_NOTEQUAL,       // !=
    TOK_LESS,           // <
    TOK_LESSEQUAL,      // <=
    TOK_GREATER,        // >
    TOK_GREATEREQUAL,   // >=

    /* Delimiters */
    TOK_LPAREN,         // (
    TOK_RPAREN,         // )
    TOK_LSQB,           // [
    TOK_RSQB,           // ]
    TOK_COLON,          // :
    TOK_COMMA,          // ,

    /* Indentation (Phase 1.3) */
    TOK_INDENT,         // Increase in indentation
    TOK_DEDENT,         // Decrease in indentation

    /* Error/Unknown */
    TOK_ERROR           // Lexical error
} TokenType;

/**
 * Token Structure
 *
 * Represents a single token with its type and associated value.
 *
 * CPython's token structure is more complex, includes:
 * - Line and column numbers
 * - Byte offset ranges
 * - Unicode handling
 *
 * Our simplified version focuses on the essentials.
 */
typedef struct {
    TokenType type;         // Token type
    char *value;            // Token value (lexeme)
    int line;               // Line number (for error messages)
    int column;             // Column number (for error messages)
} Token;

/**
 * Tokenizer State
 *
 * Maintains the state of the tokenizer as it processes input.
 *
 * CPython's tokenizer state is much more complex:
 * - Multiple buffers for lookahead
 * - Encoding detection
 * - Interactive vs file mode
 *
 * Our version keeps it simple.
 */
typedef struct {
    const char *input;      // Input string being tokenized
    size_t pos;             // Current position in input
    size_t length;          // Length of input string
    int line;               // Current line number
    int column;             // Current column number
    char current_char;      // Current character being examined
} Tokenizer;

/**
 * tokenizer_init - Initialize a tokenizer with input string
 *
 * @input: The source code string to tokenize
 *
 * Returns: Pointer to initialized Tokenizer, or NULL on error
 *
 * CPython Reference: Parser/lexer/lexer.c:tok_new()
 */
Tokenizer* tokenizer_init(const char *input);

/**
 * tokenizer_free - Free tokenizer resources
 *
 * @tokenizer: Tokenizer to free
 *
 * CPython Reference: Parser/lexer/lexer.c:tok_free()
 */
void tokenizer_free(Tokenizer *tokenizer);

/**
 * tokenizer_next_token - Get the next token from input
 *
 * @tokenizer: Tokenizer state
 *
 * Returns: Next token, or TOK_EOF when done, TOK_ERROR on error
 *
 * This is the main tokenization function. It implements a simple
 * state machine to recognize different token types.
 *
 * CPython Reference: Parser/lexer/lexer.c:tok_get() (line ~457)
 *
 * Algorithm:
 * 1. Skip whitespace (except newlines)
 * 2. Check current character to determine token type
 * 3. Consume characters for that token type
 * 4. Create and return Token
 */
Token* tokenizer_next_token(Tokenizer *tokenizer);

/**
 * token_free - Free a token's resources
 *
 * @token: Token to free
 */
void token_free(Token *token);

/**
 * token_type_name - Get string name of token type
 *
 * @type: Token type
 *
 * Returns: Human-readable name of token type (for debugging/errors)
 */
const char* token_type_name(TokenType type);

/**
 * Helper Functions (Internal)
 */

/**
 * advance - Move to the next character in input
 *
 * @tokenizer: Tokenizer state
 *
 * Updates position, line, column and current_char.
 * Handles newline for line/column tracking.
 */
void advance(Tokenizer *tokenizer);

/**
 * peek - Look at the next character without consuming it
 *
 * @tokenizer: Tokenizer state
 *
 * Returns: Next character, or '\0' if at end
 *
 * CPython uses extensive lookahead for disambiguation.
 * We keep it simple with 1-character lookahead.
 */
char peek(Tokenizer *tokenizer);

/**
 * skip_whitespace - Skip spaces and tabs (not newlines)
 *
 * @tokenizer: Tokenizer state
 *
 * Newlines are significant in Python, so we don't skip them.
 */
void skip_whitespace(Tokenizer *tokenizer);

/**
 * read_number - Read a numeric literal
 *
 * @tokenizer: Tokenizer state
 *
 * Returns: Token containing the number
 *
 * Phase 1.1: Only integers
 * Future: Floats, hex, binary, octal
 */
Token* read_number(Tokenizer *tokenizer);

/**
 * read_name - Read an identifier or keyword
 *
 * @tokenizer: Tokenizer state
 *
 * Returns: Token (TOK_NAME or keyword token)
 *
 * Identifiers: [a-zA-Z_][a-zA-Z0-9_]*
 * Keywords are recognized and returned as special token types.
 */
Token* read_name(Tokenizer *tokenizer);

/**
 * create_token - Create a token with given type and value
 *
 * @type: Token type
 * @value: Token value (will be copied)
 * @line: Line number
 * @column: Column number
 *
 * Returns: Newly allocated Token
 */
Token* create_token(TokenType type, const char *value, int line, int column);

#endif /* TOKENIZER_H */
