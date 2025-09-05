#include <iostream>
#include <unordered_map>
#include "lexer.h"

std::unordered_map<std::string, char> escapeSequences = {
    {"\\n", '\n'},
    {"\\t", '\t'},
    {"\\r", '\r'},
    {"\\\"", '\"'},
    {"\\\\", '\\'}
};

Lexer::Lexer(): filename("REPL") {
    source = "";
    pos = 0;
    keywords = {"let", "const", "if", "else", "while", "for", "func", "return", "class", "export"};

    line = 0;
    col = 0;
}
Lexer::Lexer(const std::string& filename): Lexer() {
    this->filename = filename;

    std::ifstream file(filename);
    std::stringstream buffer;
    buffer << file.rdbuf();
    source = buffer.str();
}

std::vector<Token> Lexer::tokenize(std::string code) {
    source = code;
    pos = 0;
    line = 1;
    col = 0;

    return tokenize();
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    while (true) {
        Token token = nextToken();
        tokens.push_back(token);
        if (token.type == TokenType::EndOfFile) break;
    }
    return tokens;
}

size_t Lexer::advance(int n) {
    size_t oldPos = pos;
    for (int i = 0; i < n && pos < source.size(); ++i) {
        if (source[pos] == '\n') {
            line++;
            col = 0;
        } else {
            col++;
        }
        pos++;
    }
    return oldPos;
}

void Lexer::skipWhitespace() {
    while (pos < source.size() && std::isspace(source[pos])) {
        if (source[pos] == '\n') {
            line++;
            col = 0;
        } else {
            col++;
        }
        ++pos;
    }
}

Token Lexer::nextToken() {
    skipWhitespace();
    if (pos >= source.size()) {
        return {TokenType::EndOfFile, "", {filename, line, col}};
    }

    char c = source[pos];

    // Identifier or Keyword
    if (std::isalpha(c) || c == '_') {
        size_t start = pos;
        while (pos < source.size() && (std::isalnum(source[pos]) || source[pos] == '_')) advance();
        std::string word = source.substr(start, pos - start);
        if (keywords.count(word)) {
            return {TokenType::Keyword, word, {filename, line, col}};
        } else {
            return {TokenType::Identifier, word, {filename, line, col}};
        }
    }

    // Number
    if (std::isdigit(c)) {
        size_t start = pos;
        while (pos < source.size() && std::isdigit(source[pos])) advance();
        return {TokenType::Number, source.substr(start, pos - start), {filename, line, col}};
    }

    // Symbol
    if (std::ispunct(c)) {
        advance();

        if (c == '+' && pos < source.size() && source[pos] == '+') {
            advance();
            return {TokenType::Increment, "++", {filename, line, col}};
        };
        if (c == '+') return {TokenType::Plus, "+", {filename, line, col}};
        if (c == '-') {
            if (pos < source.size() && source[pos] == '-') {
                advance();
                return {TokenType::Decrement, "--", {filename, line, col}};
            }
            return {TokenType::Minus, "-", {filename, line, col}};
        }
        if (c == '*') {
            std::string ptr = "*";
            while (pos < source.size() && source[pos] == '*') {
                advance();
                ptr += "*";
            }
            return {ptr.size() > 1 ? TokenType::Pointer : TokenType::Star, ptr, {filename, line, col}};
        }
        if (c == '!') return {TokenType::Negate, "!", {filename, line, col}};
        if (c == '/') return {TokenType::Slash, "/", {filename, line, col}};
        if (c == ';') return {TokenType::SemiColon, ";", {filename, line, col}};
        if (c == ':') return {TokenType::Colon, ":", {filename, line, col}};
        if (c == '(') return {TokenType::LParen, "(", {filename, line, col}};
        if (c == ')') return {TokenType::RParen, ")", {filename, line, col}};
        if (c == '{') return {TokenType::LCurly, "{", {filename, line, col}};
        if (c == '}') return {TokenType::RCurly, "}", {filename, line, col}};
        if (c == '[') return {TokenType::LSquare, "[", {filename, line, col}};
        if (c == ']') return {TokenType::RSquare, "]", {filename, line, col}};
        if (c == '$') return {TokenType::Dollar, "$", {filename, line, col}};
        if (c == ',') return {TokenType::Comma, ",", {filename, line, col}};
        if (c == '.') return {TokenType::Dot, ".", {filename, line, col}};
        if (c == '|') return {TokenType::Bar, "|", {filename, line, col}};
        if (c == '<') {
            if (pos < source.size() && source[pos] == '<') {
                advance();
                return {TokenType::ShiftLeft, "<<", {filename, line, col}};
            }
            if (pos < source.size() && source[pos] == '=') {
                advance();
                return {TokenType::LessEqual, "<=", {filename, line, col}};
            }
            return {TokenType::LessThan, "<", {filename, line, col}};
        }
        if (c == '>') {
            if (pos < source.size() && source[pos] == '>') {
                advance();
                return {TokenType::ShiftLeft, ">>", {filename, line, col}};
            }
            if (pos < source.size() && source[pos] == '=') {
                advance();
                return {TokenType::LessEqual, ">=", {filename, line, col}};
            }
            return {TokenType::LessThan, ">", {filename, line, col}};
        }
        if (c == '=') {
            if (pos < source.size() && source[pos] == '=') {
                advance();
                return {TokenType::Equals, "==", {filename, line, col}};
            }
            return {TokenType::Assign, "=", {filename, line, col}};
        }

        if (c == '"') {
            std::string str = "";

            if (source[pos] != '"')
                str += source[pos];

            if (source[pos] == '"') {
                advance();
                return {TokenType::String, str, {filename, line, col}};
            }

            advance();

            while (pos < source.size() && source[pos] != '"') {
                if (source[pos] == '\\') {
                    // if (pos + 1 < source.size()) {
                    //     std::string escapeSeq = source.substr(pos, 2);
                    //     if (escapeSequences.count(escapeSeq)) {
                    //         str += escapeSequences[escapeSeq];
                    //         pos += 2;
                    //         continue;
                    //     }
                    // }

                    // if (escapeSequences.count(std::string(1, source[pos]))) {
                    //     str += escapeSequences[std::string(1, source[pos])];
                    // }
                    str += source[pos];
                } else {
                    str += source[pos];
                }
                advance();
            }
            if (pos < source.size()) {
                advance();
                return {TokenType::String, str, {filename, line, col}};
            }
        }
    }

    // Unknown
    advance();
    return {TokenType::Unknown, std::string(1, c), {filename, line, col}};
}

// Example usage:
// Lexer lexer("../test/variables.mlang");
// auto tokens = lexer.tokenize();
// for (const auto& token : tokens) {
//     std::cout << "Type: " << static_cast<int>(token.type) << ", Value: " << token.value << std::endl;
// }