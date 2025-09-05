#ifndef LEXER_H
#define LEXER_H

#include "common.h"
#include "token.h"

class Lexer {
public:
    std::string filename;
    
    Lexer();
    Lexer(const std::string& filename);

    std::vector<Token> tokenize();
    std::vector<Token> tokenize(std::string code);

private:
    std::string source;
    size_t pos;
    std::unordered_set<std::string> keywords;

    size_t line;
    size_t col;

    size_t advance(int n = 1);
    void skipWhitespace();
    Token nextToken();
};

#endif // LEXER_H