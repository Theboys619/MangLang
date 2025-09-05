#ifndef TOKEN_H
#define TOKEN_H

#include "common.h"

enum class TokenType {
    Identifier,
    Keyword,
    Number,
    String,
    Assign,
    Equals,
    Dollar,
    Increment,
    Decrement,
    Negate,
    Plus,
    Minus,
    Star,
    Pointer,
    LessThan,
    LessEqual,
    GreaterThan,
    GreaterEqual,
    ShiftLeft,
    ShiftRight,
    Slash,
    Dot,
    Comma,
    SemiColon,
    Colon,
    Bar,
    LParen,
    RParen,
    LCurly,
    RCurly,
    LSquare,
    RSquare,
    EndOfFile,
    Unknown
};

struct FileInfo {
    std::string filename;
    size_t line;
    size_t column;
};

struct Token {
    TokenType type;
    std::string value;
    FileInfo fileInfo;
};

#endif // TOKEN_H