#pragma once

#include "common.h"
#include "token.h"

enum class NodeType {
    Expression,
    Statement,
    Literal,
    Identifier,
    BinaryOp,
    UnaryOp,
    FunctionCall,
    MCCommand,
    ExpressionStatement,
    VariableDeclaration,
    Assignment,
    Block,
    IfStatement,
    WhileStatement,
    ForStatement,
    ReturnStatement,
    FunctionDeclaration,
    Class,
    TypeAnnotation
};

// Base AST node
struct Node {
    NodeType nodeType;
    Token token;

    Node* property;
    bool propertyIsSubscript;

    Node();

    virtual void print() = 0;
};

// Expression and Statement base structs
struct Expression : Node {
    Expression();

    virtual void print() = 0;
};

struct Statement : Node {
    virtual void print() = 0;
};

// Expressions
struct Literal : Expression {
    enum class Type { Int, Float, String, Bool };
    Type type;
    std::string value;

    void print();
};

struct Identifier : Expression {
    std::string name;

    void print();
};

struct BinaryOp : Expression {
    std::string op;
    Expression* left;
    Expression* right;

    TokenType opType;
    
    void print();
};

struct UnaryOp : Expression {
    std::string op;
    Expression* operand;
    TokenType opType;

    void print();
};

struct FunctionCall : Expression {
    Expression* callee;
    std::vector<Expression*> arguments;

    void print();
};

struct MCCommand : Expression {
    std::string command;
    std::vector<Expression*> arguments;

    void print();
};

// Statements
struct ExpressionStatement : Statement {
    Expression* expression;

    void print();
};

struct VariableDeclaration : Statement {
    std::string name;
    Expression* initializer;

    void print();
};

struct Assignment : Statement {
    std::string name;
    Expression* left;
    Expression* value;
    
    void print();
};

struct Block : Statement {
    std::vector<Statement*> statements;

    void print();
};

struct IfStatement : Statement {
    Expression* condition;
    Block* thenBranch;
    Block* elseBranch;

    void print();
};

struct WhileStatement : Statement {
    Expression* condition;
    Block* body;

    void print();
};

struct ForStatement : Statement {
    Statement* variable;
    Expression* condition;
    Expression* iteration;
    Block* body;

    void print();
};

struct ReturnStatement : Statement {
    Expression* value;

    void print();
};

struct FunctionParameters {
    std::string parameter;
};

struct FunctionDeclaration : Statement {
    std::string name;

    std::vector<FunctionParameters> parameters;

    Block* body;

    bool external;

    void print();
};

struct Class : Statement {
    std::string name;
    std::vector<FunctionDeclaration*> methods;

    std::vector<std::string> properties;

    void print();
};