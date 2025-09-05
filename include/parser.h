#ifndef PARSER_H
#define PARSER_H

#include "ast.h"
#include "lexer.h"

class Parser {
    std::vector<Token> tokens;
    size_t pos;

    Token& current();
    bool atEnd();
    void advance();
    bool match(TokenType type);
    bool matchKeyword(std::string keyword);
public:
    Parser(const std::vector<Token>& toks);

    Block* parse();
private:
    Node* parseDotAccess();

    Node* parseClass();

    Node* parseVariableDecl();
    
    Node* parseIfStatement();
    Node* parseFunctionDecl();

    Node* parseStatement();
    Node* parseExpression(int precedence = 0);
    
    Node* parseUnary();
    Node* parsePrimary();
};

#endif // PARSER_H