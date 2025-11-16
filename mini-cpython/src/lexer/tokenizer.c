/**
 * tokenizer.c - Mini-CPython Tokenizer Implementation
 *
 * Phase 1.1: Basic tokenization with integers and operators
 *
 * This implements a simple state-machine based tokenizer that converts
 * Python source code into a stream of tokens.
 *
 * CPython Reference: /home/user/cpython/Parser/lexer/lexer.c (~2000 lines)
 * Our Version: ~300 lines (simplified)
 *
 * Key Simplifications from CPython:
 * 1. ASCII only (CPython handles full Unicode)
 * 2. No encoding detection (CPython auto-detects UTF-8, UTF-16, etc.)
 * 3. Simple error messages (CPython has detailed error recovery)
 * 4. No interactive mode special handling
 * 5. Single character lookahead (CPython has extensive lookahead)
 *
 * ADR: See docs/adrs/001-tokenizer-design.md
 */

#define _POSIX_C_SOURCE 200809L
#include "tokenizer.h"

/**
 * tokenizer_init - Initialize a tokenizer with input string
 *
 * CPython Reference: tok_new() in Parser/lexer/lexer.c:~200
 *
 * CPython's tokenizer initialization is complex:
 * - Opens files, detects encoding, sets up buffers
 * - Handles stdin for interactive mode
 * - Sets up indentation stack
 *
 * Our version is much simpler - just stores the input string.
 */
Tokenizer* tokenizer_init(const char *input) {
    if (!input) {
        return NULL;
    }

    Tokenizer *tokenizer = (Tokenizer*)malloc(sizeof(Tokenizer));
    if (!tokenizer) {
        return NULL;
    }

    tokenizer->input = input;
    tokenizer->pos = 0;
    tokenizer->length = strlen(input);
    tokenizer->line = 1;
    tokenizer->column = 1;
    tokenizer->current_char = input[0];

    return tokenizer;
}

/**
 * tokenizer_free - Free tokenizer resources
 *
 * CPython Reference: tok_free() in Parser/lexer/lexer.c:~250
 */
void tokenizer_free(Tokenizer *tokenizer) {
    if (tokenizer) {
        free(tokenizer);
    }
}

/**
 * advance - Move to the next character
 *
 * Updates position, line, column tracking.
 * Handles newlines for line counting.
 *
 * CPython Reference: tok_nextc() in Parser/lexer/lexer.c:~234
 */
void advance(Tokenizer *tokenizer) {
    if (tokenizer->pos >= tokenizer->length) {
        tokenizer->current_char = '\0';
        return;
    }

    // Track newlines for line numbering
    if (tokenizer->current_char == '\n') {
        tokenizer->line++;
        tokenizer->column = 1;
    } else {
        tokenizer->column++;
    }

    tokenizer->pos++;
    if (tokenizer->pos < tokenizer->length) {
        tokenizer->current_char = tokenizer->input[tokenizer->pos];
    } else {
        tokenizer->current_char = '\0';
    }
}

/**
 * peek - Look ahead one character without consuming
 *
 * CPython has more sophisticated lookahead in tok_get().
 * We keep it simple with single character lookahead.
 */
char peek(Tokenizer *tokenizer) {
    if (tokenizer->pos + 1 < tokenizer->length) {
        return tokenizer->input[tokenizer->pos + 1];
    }
    return '\0';
}

/**
 * skip_whitespace - Skip spaces and tabs
 *
 * IMPORTANT: We do NOT skip newlines, as they are significant in Python!
 * Newlines mark the end of logical lines.
 *
 * CPython Reference: Lines ~400-450 in Parser/lexer/lexer.c
 */
void skip_whitespace(Tokenizer *tokenizer) {
    while (tokenizer->current_char == ' ' || tokenizer->current_char == '\t') {
        advance(tokenizer);
    }
}

/**
 * create_token - Create a token
 *
 * Allocates memory and copies the value string.
 */
Token* create_token(TokenType type, const char *value, int line, int column) {
    Token *token = (Token*)malloc(sizeof(Token));
    if (!token) {
        return NULL;
    }

    token->type = type;
    token->line = line;
    token->column = column;

    if (value) {
        token->value = strdup(value);  // strdup allocates and copies
    } else {
        token->value = NULL;
    }

    return token;
}

/**
 * token_free - Free a token
 */
void token_free(Token *token) {
    if (token) {
        if (token->value) {
            free(token->value);
        }
        free(token);
    }
}

/**
 * read_number - Read a numeric literal
 *
 * Phase 1.1: Only decimal integers
 * Future phases: floats, hex (0x), binary (0b), octal (0o)
 *
 * CPython Reference: Lines ~900-1100 in Parser/lexer/lexer.c
 * CPython handles: int, float, complex, different bases
 */
Token* read_number(Tokenizer *tokenizer) {
    int start_line = tokenizer->line;
    int start_column = tokenizer->column;

    // Collect digits
    char buffer[256];  // Enough for most numbers
    int i = 0;

    while (isdigit(tokenizer->current_char) && i < 255) {
        buffer[i++] = tokenizer->current_char;
        advance(tokenizer);
    }

    buffer[i] = '\0';

    return create_token(TOK_NUMBER, buffer, start_line, start_column);
}

/**
 * read_name - Read an identifier or keyword
 *
 * Python identifiers: [a-zA-Z_][a-zA-Z0-9_]*
 *
 * CPython Reference: Lines ~700-800 in Parser/lexer/lexer.c
 * CPython handles: Unicode identifiers (PEP 3131)
 * We handle: ASCII only
 */
Token* read_name(Tokenizer *tokenizer) {
    int start_line = tokenizer->line;
    int start_column = tokenizer->column;

    char buffer[256];
    int i = 0;

    // First character: letter or underscore
    // Subsequent characters: letter, digit, or underscore
    while ((isalnum(tokenizer->current_char) || tokenizer->current_char == '_') && i < 255) {
        buffer[i++] = tokenizer->current_char;
        advance(tokenizer);
    }

    buffer[i] = '\0';

    // Check for keywords
    // Phase 1.1: Just recognize them, will implement in parser later
    if (strcmp(buffer, "def") == 0) return create_token(TOK_DEF, buffer, start_line, start_column);
    if (strcmp(buffer, "if") == 0) return create_token(TOK_IF, buffer, start_line, start_column);
    if (strcmp(buffer, "else") == 0) return create_token(TOK_ELSE, buffer, start_line, start_column);
    if (strcmp(buffer, "elif") == 0) return create_token(TOK_ELIF, buffer, start_line, start_column);
    if (strcmp(buffer, "while") == 0) return create_token(TOK_WHILE, buffer, start_line, start_column);
    if (strcmp(buffer, "for") == 0) return create_token(TOK_FOR, buffer, start_line, start_column);
    if (strcmp(buffer, "in") == 0) return create_token(TOK_IN, buffer, start_line, start_column);
    if (strcmp(buffer, "return") == 0) return create_token(TOK_RETURN, buffer, start_line, start_column);
    if (strcmp(buffer, "print") == 0) return create_token(TOK_PRINT, buffer, start_line, start_column);

    // Otherwise, it's an identifier
    return create_token(TOK_NAME, buffer, start_line, start_column);
}

/**
 * tokenizer_next_token - Main tokenization function
 *
 * This implements a simple state machine to recognize tokens.
 *
 * CPython Reference: tok_get() in Parser/lexer/lexer.c:~457
 *
 * CPython's tok_get() is ~400 lines and handles:
 * - Indentation tracking
 * - Line continuation (\)
 * - Parentheses/bracket nesting
 * - Comments
 * - String literals (many varieties)
 * - Error recovery
 *
 * Our Phase 1.1 version handles:
 * - Basic tokens: numbers, names, operators
 * - Newlines
 * - Simple error reporting
 *
 * Algorithm:
 * 1. Skip whitespace (not newlines)
 * 2. Check current character to determine token type
 * 3. Dispatch to appropriate read function or create token directly
 * 4. Return token
 */
Token* tokenizer_next_token(Tokenizer *tokenizer) {
    // Skip whitespace (spaces and tabs, not newlines)
    skip_whitespace(tokenizer);

    int start_line = tokenizer->line;
    int start_column = tokenizer->column;

    char current = tokenizer->current_char;

    // End of file
    if (current == '\0') {
        return create_token(TOK_EOF, NULL, start_line, start_column);
    }

    // Newline (significant in Python!)
    if (current == '\n') {
        advance(tokenizer);
        return create_token(TOK_NEWLINE, "\n", start_line, start_column);
    }

    // Numbers
    if (isdigit(current)) {
        return read_number(tokenizer);
    }

    // Identifiers and keywords
    if (isalpha(current) || current == '_') {
        return read_name(tokenizer);
    }

    // Operators and delimiters
    // We need to handle multi-character operators like ==, !=, <=, >=

    switch (current) {
        case '+':
            advance(tokenizer);
            return create_token(TOK_PLUS, "+", start_line, start_column);

        case '-':
            advance(tokenizer);
            return create_token(TOK_MINUS, "-", start_line, start_column);

        case '*':
            advance(tokenizer);
            return create_token(TOK_STAR, "*", start_line, start_column);

        case '/':
            advance(tokenizer);
            return create_token(TOK_SLASH, "/", start_line, start_column);

        case '%':
            advance(tokenizer);
            return create_token(TOK_PERCENT, "%", start_line, start_column);

        case '=':
            advance(tokenizer);
            if (tokenizer->current_char == '=') {
                advance(tokenizer);
                return create_token(TOK_EQEQUAL, "==", start_line, start_column);
            }
            return create_token(TOK_EQUAL, "=", start_line, start_column);

        case '!':
            advance(tokenizer);
            if (tokenizer->current_char == '=') {
                advance(tokenizer);
                return create_token(TOK_NOTEQUAL, "!=", start_line, start_column);
            }
            // Just '!' is an error in Python
            return create_token(TOK_ERROR, "!", start_line, start_column);

        case '<':
            advance(tokenizer);
            if (tokenizer->current_char == '=') {
                advance(tokenizer);
                return create_token(TOK_LESSEQUAL, "<=", start_line, start_column);
            }
            return create_token(TOK_LESS, "<", start_line, start_column);

        case '>':
            advance(tokenizer);
            if (tokenizer->current_char == '=') {
                advance(tokenizer);
                return create_token(TOK_GREATEREQUAL, ">=", start_line, start_column);
            }
            return create_token(TOK_GREATER, ">", start_line, start_column);

        case '(':
            advance(tokenizer);
            return create_token(TOK_LPAREN, "(", start_line, start_column);

        case ')':
            advance(tokenizer);
            return create_token(TOK_RPAREN, ")", start_line, start_column);

        case '[':
            advance(tokenizer);
            return create_token(TOK_LSQB, "[", start_line, start_column);

        case ']':
            advance(tokenizer);
            return create_token(TOK_RSQB, "]", start_line, start_column);

        case ':':
            advance(tokenizer);
            return create_token(TOK_COLON, ":", start_line, start_column);

        case ',':
            advance(tokenizer);
            return create_token(TOK_COMMA, ",", start_line, start_column);

        default:
            // Unknown character - error
            char error_char[2] = {current, '\0'};
            advance(tokenizer);
            return create_token(TOK_ERROR, error_char, start_line, start_column);
    }
}

/**
 * token_type_name - Get human-readable name for token type
 *
 * Useful for debugging and error messages.
 */
const char* token_type_name(TokenType type) {
    switch (type) {
        case TOK_EOF: return "EOF";
        case TOK_NEWLINE: return "NEWLINE";
        case TOK_NAME: return "NAME";
        case TOK_NUMBER: return "NUMBER";
        case TOK_STRING: return "STRING";
        case TOK_DEF: return "DEF";
        case TOK_IF: return "IF";
        case TOK_ELSE: return "ELSE";
        case TOK_ELIF: return "ELIF";
        case TOK_WHILE: return "WHILE";
        case TOK_FOR: return "FOR";
        case TOK_IN: return "IN";
        case TOK_RETURN: return "RETURN";
        case TOK_PRINT: return "PRINT";
        case TOK_PLUS: return "PLUS";
        case TOK_MINUS: return "MINUS";
        case TOK_STAR: return "STAR";
        case TOK_SLASH: return "SLASH";
        case TOK_PERCENT: return "PERCENT";
        case TOK_EQUAL: return "EQUAL";
        case TOK_EQEQUAL: return "EQEQUAL";
        case TOK_NOTEQUAL: return "NOTEQUAL";
        case TOK_LESS: return "LESS";
        case TOK_LESSEQUAL: return "LESSEQUAL";
        case TOK_GREATER: return "GREATER";
        case TOK_GREATEREQUAL: return "GREATEREQUAL";
        case TOK_LPAREN: return "LPAREN";
        case TOK_RPAREN: return "RPAREN";
        case TOK_LSQB: return "LSQB";
        case TOK_RSQB: return "RSQB";
        case TOK_COLON: return "COLON";
        case TOK_COMMA: return "COMMA";
        case TOK_INDENT: return "INDENT";
        case TOK_DEDENT: return "DEDENT";
        case TOK_ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}
