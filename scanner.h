/*
 * Token definitions and scanner entry points for Ashia source text.
 *
 * The parser/compiler consumes Token values produced by this module.
 */
#ifndef a_ashia_scanner_h
#define a_ashia_scanner_h

typedef enum
{
    // Single-character punctuation tokens.
    TOKEN_LEFT_PAREN,
    TOKEN_RIGHT_PAREN,
    TOKEN_LEFT_BRACE,
    TOKEN_RIGHT_BRACE,
    TOKEN_COMMA,
    TOKEN_DOT,
    TOKEN_MINUS,
    TOKEN_PLUS,
    TOKEN_SEMICOLON,
    TOKEN_SLASH,
    TOKEN_STAR,
    // Operators that may be one or two characters.
    TOKEN_BANG,
    TOKEN_BANG_EQUAL,
    TOKEN_EQUAL,
    TOKEN_EQUAL_EQUAL,
    TOKEN_GREATER,
    TOKEN_GREATER_EQUAL,
    TOKEN_LESS,
    TOKEN_LESS_EQUAL,
    // Literal and identifier tokens.
    TOKEN_IDENTIFIER,
    TOKEN_STRING,
    TOKEN_NUMBER,
    // Reserved words recognized by identifierType().
    TOKEN_AND,
    TOKEN_CLASS,
    TOKEN_ELSE,
    TOKEN_FALSE,
    TOKEN_FOR,
    TOKEN_FUN,
    TOKEN_IF,
    TOKEN_NIL,
    TOKEN_OR,
    TOKEN_PRINT,
    TOKEN_RETURN,
    TOKEN_SUPER,
    TOKEN_THIS,
    TOKEN_TRUE,
    TOKEN_VAR,
    TOKEN_WHILE,

    // Internal-only tokens used for scanning and parse error reporting.
    TOKEN_ERROR,
    TOKEN_EOF
} TokenType;

typedef struct
{
    TokenType type;
    // start points into the original source buffer instead of owning a copy.
    const char *start;
    int length;
    int line;
} Token;

// Prepare the scanner to read a new source buffer.
void initScanner(const char *source);

// Consume and return the next token from the current source buffer.
Token scanToken();

#endif
