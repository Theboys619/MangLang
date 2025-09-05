#include "ast.h"
#include "lexer.h"
#include "parser.h"
#include <vector>
#include <memory>
#include <stdexcept>

void FunctionDeclaration::print() {
    std::cout << "FunctionDeclaration: " << name << "\n";
    std::cout << "Return: ";
    std::cout << "\nExternal: " << (external ? "true" : "false") << "\n";

    std::cout << "Parameters: ";
    for (const auto& param : parameters) {
        std::cout << param.parameter << "\n";
    }
    std::cout << "\nBody:\n";
    body->print();
}

void FunctionCall::print() {
    std::cout << "FunctionCall:\n";
    std::cout << "Callee:\n";
    callee->print();
    std::cout << "Arguments:\n";
    for (const auto& arg : arguments) {
        arg->print();
    }

    std::cout << "Property:\n";
    
    if (property)
        property->print();
}

void Identifier::print() {
    std::cout << "Identifier: " << name << "\n";
}

void Literal::print() {
    std::cout << "Literal: " << value << " (Type: ";
    switch (type) {
        case Type::Int: std::cout << "Int"; break;
        case Type::Float: std::cout << "Float"; break;
        case Type::String: std::cout << "String"; break;
        case Type::Bool: std::cout << "Bool"; break;
    }
    std::cout << ")\n";
}

void BinaryOp::print() {
    std::cout << "BinaryOp: " << op << "\n";
    std::cout << "Left Operand:\n";
    left->print();
    std::cout << "Right Operand:\n";
    right->print();
}

void UnaryOp::print() {
    std::cout << "UnaryOp: " << op << "\n";
    std::cout << "Operand:\n";
    operand->print();
}

void Assignment::print() {
    std::cout << "Assignment: " << name << "\n";
    std::cout << "Value:\n";
    value->print();
}

void Block::print() {
    std::cout << "[\n";
    for (const auto& stmt : statements) {
        stmt->print();
    }
    std::cout << "]\n";
}

void IfStatement::print() {
    std::cout << "IfStatement:\n";
    std::cout << "Condition:\n";
    condition->print();
    std::cout << "Then Branch:\n";
    thenBranch->print();
    if (elseBranch) {
        std::cout << "Else Branch:\n";
        elseBranch->print();
    }
}

void VariableDeclaration::print() {
    std::cout << "VariableDeclaration: " << name << "\n";
    std::cout << "Initializer:\n";
    initializer->print();
}

void MCCommand::print() {
    std::cout << "MCCommand: " << command << "\n";
    std::cout << "Arguments:\n";
    for (const auto& arg : arguments) {
        arg->print();
    }
}

void ReturnStatement::print() {
    std::cout << "ReturnStatement:\n";
    std::cout << "Value:\n";
    value->print();
}

void WhileStatement::print() {
    std::cout << "WhileStatement:\n";
    std::cout << "Condition:\n";
    condition->print();
    std::cout << "Body:\n";
    body->print();
}

void ForStatement::print() {
    std::cout << "ForStatement:\n";
    std::cout << "Iteration:\n";
    iteration->print();
    std::cout << "Condition:\n";
    condition->print();
    std::cout << "Body:\n";
    body->print();
}

void Class::print() {
    std::cout << "Class: " << name << "\n";
    std::cout << "Properties:\n";
    for (const auto& prop : properties) {
        std::cout << prop << "\n";
    }
    std::cout << "Methods:\n";
    for (const auto& method : methods) {
        method->print();
    }
}

// Operator precedence table
int getPrecedence(TokenType type) {
    switch (type) {
        case TokenType::Plus:
        case TokenType::Increment:
        case TokenType::Decrement:
        case TokenType::Minus: return 10;
        case TokenType::Star:
        case TokenType::Slash: return 20;
        case TokenType::Equals: return 30;
        case TokenType::LessThan: return 5;
        case TokenType::LessEqual: return 5;
        case TokenType::GreaterThan: return 5;
        case TokenType::GreaterEqual: return 5;
        case TokenType::ShiftLeft: return 5;
        case TokenType::ShiftRight: return 5;
        default: return -1;
    }
}

/* PARSER */

// PRIVATE //

Node::Node() {
    property = nullptr;
    propertyIsSubscript = false;
}

Expression::Expression() {
    property = nullptr;
    propertyIsSubscript = false;
}

Token& Parser::current() { return tokens[pos]; }
bool Parser::atEnd() { return pos >= tokens.size(); }
void Parser::advance() { if (!atEnd()) ++pos; }
bool Parser::match(TokenType type) {
    if (!atEnd() && current().type == type) {
        advance();
        return true;
    }
    return false;
}
bool Parser::matchKeyword(std::string keyword) {
    if (!atEnd() && current().type == TokenType::Keyword && current().value == keyword) {
        advance();
        return true;
    }
    return false;
}

// PUBLIC //

Parser::Parser(const std::vector<Token>& toks) : tokens(toks), pos(0) {}

Block* Parser::parse() {
    Token blockToken = current();
    std::vector<Statement*> statements;
    while (!atEnd()) {
        Statement* statement = (Statement*)parseStatement();
        if (statement == nullptr) {
            // If we reach an end of file or an unexpected token, we stop parsing
            break;
        }

        statements.push_back(statement);
    }

    Block* block = new Block();
    block->statements = statements;
    block->nodeType = NodeType::Block;
    block->token = blockToken;

    return block;
}

// PRIVATE //

Node* Parser::parseDotAccess() {
    bool wasSquare = current().type == TokenType::LSquare;
    if (!match(TokenType::Dot) && !match(TokenType::LSquare)) return nullptr;

    Expression* dotExpr = wasSquare ? (Expression*)parseExpression() : (Expression*)parsePrimary();
    dotExpr->propertyIsSubscript = wasSquare;

    if (wasSquare && current().type == TokenType::RSquare) {
        advance();
    } else if (wasSquare) {
        throw std::runtime_error("Expected ']' after array access");
    }

    if (match(TokenType::LParen)) {
        std::vector<Expression*> args;
        Token funcCallToken = current();
        if (!match(TokenType::RParen)) {
            do {
                args.push_back((Expression*)parseExpression());
            } while (match(TokenType::Comma));
            if (!match(TokenType::RParen))
                throw std::runtime_error("Expected ')'");
        }

        FunctionCall* funcCall = new FunctionCall();
        funcCall->nodeType = NodeType::FunctionCall;
        funcCall->token = funcCallToken;
        funcCall->callee = dotExpr;
        funcCall->arguments = args;
        funcCall->propertyIsSubscript = dotExpr->propertyIsSubscript;

        funcCall->property = (Expression*)parseDotAccess();

        return funcCall;
    }

    return dotExpr;
}

Node* Parser::parseVariableDecl() {
    VariableDeclaration* varDecl = new VariableDeclaration();

    varDecl->nodeType = NodeType::VariableDeclaration;

    if (current().type != TokenType::Identifier) {
        throw std::runtime_error("Expected variable name");
    }
    varDecl->name = current().value;
    varDecl->token = current();
    advance();

    if (!match(TokenType::Assign)) {
        if (!match(TokenType::SemiColon)) {
            throw std::runtime_error("Expected '=' or ';' after variable declaration");
        }

        varDecl->initializer = nullptr;
    } else {
        varDecl->initializer = (Expression*)parseExpression();                    
    }

    if (current().type == TokenType::SemiColon)
        advance();

    return varDecl;
}

Node* Parser::parseIfStatement() {
    IfStatement* ifStmt = new IfStatement();
    ifStmt->nodeType = NodeType::IfStatement;
    ifStmt->token = current();

    if (!match(TokenType::LParen))
        throw std::runtime_error("Expected '(' for if condition");

    ifStmt->condition = (Expression*)parseExpression();

    if (!match(TokenType::RParen))
        throw std::runtime_error("Expected ')' for if condition");

    bool wasCurly = match(TokenType::LCurly);

    ifStmt->thenBranch = new Block();
    ifStmt->thenBranch->nodeType = NodeType::Block;
    ifStmt->thenBranch->token = current();

    if (wasCurly) {
        while (!match(TokenType::RCurly)) {
            ifStmt->thenBranch->statements.push_back((Statement*)parseStatement());
        }
    } else {
        ifStmt->thenBranch->statements.push_back((Statement*)parseStatement());
    }

    if (matchKeyword("else")) {
        wasCurly = match(TokenType::LCurly);

        ifStmt->elseBranch = new Block();
        ifStmt->elseBranch->nodeType = NodeType::Block;
        ifStmt->elseBranch->token = current();

        if (wasCurly) {
            while (!match(TokenType::RCurly)) {
                ifStmt->elseBranch->statements.push_back((Statement*)parseStatement());
            }
        } else {
            ifStmt->elseBranch->statements.push_back((Statement*)parseStatement());
        }
    }

    return ifStmt;
}

Node* Parser::parseClass() {
    if (current().type != TokenType::Identifier)
        throw std::runtime_error("Expected class name");

    std::string className = current().value;
    Token classToken = current();
    advance();

    if (!match(TokenType::LCurly))
        throw std::runtime_error("Expected '{' for class body");

    std::vector<FunctionDeclaration*> methods = {};
    std::vector<std::string> properties = {};
    std::vector<Statement*> assigns = {};

    bool hasConstructor = false;
    int constructorIndex = 0;
    int methodsCount = 0;

    while (!match(TokenType::RCurly)) {
        Statement* stmt = (Statement*)parseStatement();

        if (stmt->nodeType != NodeType::FunctionDeclaration && stmt->nodeType != NodeType::Identifier && stmt->nodeType != NodeType::Assignment) {
            throw std::runtime_error("Only method declarations and property declarations are allowed in class body");
        }

        if (stmt->nodeType == NodeType::FunctionDeclaration) {
            if (((FunctionDeclaration*)stmt)->name == className) {
                if (hasConstructor) {
                    throw std::runtime_error("Multiple constructors defined in class " + className);
                }

                hasConstructor = true;
                constructorIndex = methodsCount;
            }
            methods.push_back((FunctionDeclaration*)stmt);
            methodsCount++;
        } else if (stmt->nodeType == NodeType::Identifier) {
            properties.push_back(((Identifier*)stmt)->name);
        } else if (stmt->nodeType == NodeType::Assignment) {
            properties.push_back(((Assignment*)stmt)->name);

            if (hasConstructor) {
                FunctionDeclaration* constructor = (FunctionDeclaration*)methods[constructorIndex];
                constructor->body->statements.insert(constructor->body->statements.begin(), stmt);
            } else {
                assigns.push_back(stmt);
            }
        }
    }

    if (hasConstructor) {
        FunctionDeclaration* constructor = (FunctionDeclaration*)methods[constructorIndex];
        constructor->body->statements.insert(constructor->body->statements.begin(), assigns.begin(), assigns.end());
    }

    Class* classDecl = new Class();
    classDecl->nodeType = NodeType::Class;
    classDecl->name = className;
    classDecl->methods = methods;
    classDecl->properties = properties;
    classDecl->token = classToken;

    return classDecl;
}

Node* Parser::parseStatement() {
    if (matchKeyword("func")) {
        return parseFunctionDecl();
    }

    if (matchKeyword("return")) {
        ReturnStatement* returnStmt = new ReturnStatement();
        returnStmt->nodeType = NodeType::ReturnStatement;
        returnStmt->token = current();

        if (match(TokenType::SemiColon)) {
            returnStmt->value = nullptr;

            return returnStmt;
        }

        Expression* returnValue = (Expression*)parseExpression();
        if (!returnValue) throw std::runtime_error("Expected return value");
        
        returnStmt->value = returnValue;

        return returnStmt;
    }

    if (matchKeyword("class")) {
        return parseClass();
    }

    if (matchKeyword("let")) {
        return parseVariableDecl();
    }

    if (matchKeyword("if")) {
        return parseIfStatement();
    }

    if (matchKeyword("while")) {
        WhileStatement* whileStmt = new WhileStatement();
        whileStmt->nodeType = NodeType::WhileStatement;
        whileStmt->token = current();

        whileStmt->body = new Block();
        whileStmt->body->nodeType = NodeType::Block;

        if (!match(TokenType::LParen))
            throw std::runtime_error("Expected '(' for while condition");

        whileStmt->condition = (Expression*)parseExpression();

        if (!match(TokenType::RParen))
            throw std::runtime_error("Expected ')' for while condition");

        if (!match(TokenType::LCurly))
            throw std::runtime_error("Expected '{' for while body");

        whileStmt->body->token = current();

        while (!match(TokenType::RCurly)) {
            whileStmt->body->statements.push_back((Statement*)parseStatement());
        }

        return whileStmt;
    }

    if (matchKeyword("for")) {
        ForStatement* forStmt = new ForStatement();
        forStmt->nodeType = NodeType::ForStatement;
        forStmt->token = current();

        forStmt->body = new Block();
        forStmt->body->nodeType = NodeType::Block;

        if (!match(TokenType::LParen))
            throw std::runtime_error("Expected '(' for 'for' statement");

        forStmt->variable = (Statement*)parseStatement();

            if (current().type == TokenType::SemiColon)
            advance();

        forStmt->condition = (Expression*)parseExpression();

        if (current().type == TokenType::SemiColon)
            advance();

        forStmt->iteration = (Expression*)parseExpression();

        if (current().type == TokenType::SemiColon)
            advance();

        if (!match(TokenType::RParen))
            throw std::runtime_error("Expected ')' for 'for' statement");

        if (!match(TokenType::LCurly))
            throw std::runtime_error("Expected '{' for 'for' body");
        
        forStmt->body->token = current();

        while (!match(TokenType::RCurly)) {
            forStmt->body->statements.push_back((Statement*)parseStatement());
        }

        return forStmt;
    }

    return parseExpression();
}

Node* Parser::parseFunctionDecl() {
    if (current().type != TokenType::Identifier)
        throw std::runtime_error("Expected function name");

    std::string name = current().value;
    Token funcToken = current();
    advance();

    if (!match(TokenType::LParen))
        throw std::runtime_error("Expected '(' after function name");
    std::vector<FunctionParameters> params;
    if (!match(TokenType::RParen)) {
        do {
            if (current().type != TokenType::Identifier)
                throw std::runtime_error("Expected parameter name");

            std::string paramName = current().value;
            advance();

            FunctionParameters param;
            param.parameter = paramName;

            params.push_back(param);

        } while (match(TokenType::Comma));
        if (!match(TokenType::RParen))
            throw std::runtime_error("Expected ')'");
    }
    if (!match(TokenType::LCurly))
        throw std::runtime_error("Expected '{' for function body");
    std::vector<Statement*> body;
    Token blockToken = current();
    while (!match(TokenType::RCurly)) {
        body.push_back((Statement*)parseStatement());
    }

    FunctionDeclaration* funcDecl = new FunctionDeclaration();
    funcDecl->name = name;
    funcDecl->parameters = params;
    funcDecl->body = new Block();
    funcDecl->body->token = blockToken;
    funcDecl->body->nodeType = NodeType::Block;
    funcDecl->body->statements = body;
    funcDecl->external = false;
    funcDecl->nodeType = NodeType::FunctionDeclaration;
    funcDecl->token = funcToken;

    return funcDecl;
}

Node* Parser::parseExpression(int precedence) {
    auto left = parseUnary();
    while (!atEnd()) {
        int currPrec = getPrecedence(current().type);

        if (current().type == TokenType::Increment || current().type == TokenType::Decrement) {
            BinaryOp* binOp = new BinaryOp();
            binOp->nodeType = NodeType::BinaryOp;
            binOp->op = current().value;
            binOp->opType = current().type;
            binOp->left = (Expression*)left;
            binOp->right = (Expression*)left;
            binOp->token = current();
            advance();
            return binOp;
        }

        if (currPrec < precedence) break;
        Token op = current();
        advance();
        auto right = parseExpression(currPrec + 1);

        BinaryOp* binOp = new BinaryOp();
        binOp->nodeType = NodeType::BinaryOp;
        binOp->op = op.value;
        binOp->opType = op.type;
        binOp->left = (Expression*)left;
        binOp->right = (Expression*)right;
        binOp->token = op;

        left = binOp;
    }

    return left;
}

Node* Parser::parseUnary() {
    if (current().type == TokenType::Minus || current().type == TokenType::Negate || current().type == TokenType::Increment || current().type == TokenType::Decrement || current().type == TokenType::Star || current().type == TokenType::Pointer) {
        Token op = current();
        advance();
        auto operand = parseUnary();
        
        UnaryOp* unary = new UnaryOp();
        unary->nodeType = NodeType::UnaryOp;
        unary->op = op.value;
        unary->opType = op.type;
        unary->operand = (Expression*)operand;
        unary->token = op;

        return unary;
    }
    return parsePrimary();
}

Node* Parser::parsePrimary() {
    if (current().type == TokenType::Number) {
        Token numberToken = current();
        int value = std::stoi(current().value);
        advance();
        Literal* lit = new Literal();
        lit->nodeType = NodeType::Literal;
        lit->type = Literal::Type::Int;
        lit->value = std::to_string(value);
        lit->token = numberToken;

        if (current().type == TokenType::SemiColon)
            advance();

        return lit;
    }

    if (current().type == TokenType::String) {
        Literal* lit = new Literal();
        lit->nodeType = NodeType::Literal;
        lit->type = Literal::Type::String;
        lit->value = current().value;
        lit->token = current();
        advance();

        if (current().type == TokenType::SemiColon)
            advance();

        return lit;
    }

    if (current().type == TokenType::Identifier) {
        std::string name = current().value;
        Token idToken = current();
        advance();

        Identifier* identifier = new Identifier();
        identifier->name = name;
        identifier->nodeType = NodeType::Identifier;
        identifier->token = idToken;

        if (match(TokenType::Assign)) {
            auto expr = parseExpression();

            Assignment* assignment = new Assignment();
            assignment->name = name;
            assignment->left = identifier;
            assignment->value = (Expression*)expr;
            assignment->nodeType = NodeType::Assignment;
            assignment->token = idToken;
            assignment->property = nullptr;

            if (current().type == TokenType::SemiColon)
                advance();

            return assignment;
        }

        if (match(TokenType::LParen)) {
            // Function call in expression
            std::vector<Expression*> args;
            Token funcCallToken = current();
            if (!match(TokenType::RParen)) {
                do {
                    args.push_back((Expression*)parseExpression());
                } while (match(TokenType::Comma));
                if (!match(TokenType::RParen))
                    throw std::runtime_error("Expected ')'");
            }

            Identifier* identifier = new Identifier();
            identifier->name = name;
            identifier->nodeType = NodeType::Identifier;
            identifier->token = idToken;
            identifier->property = nullptr;

            FunctionCall* funcCall = new FunctionCall();
            funcCall->callee = identifier;
            funcCall->arguments = args;
            funcCall->nodeType = NodeType::FunctionCall;
            funcCall->token = funcCallToken;

            funcCall->property = (Expression*)parseDotAccess();

            if (match(TokenType::Assign)) {
                if (funcCall->property == nullptr) {
                    throw std::runtime_error("Invalid assignment target. Did you mean to assign to the function call's return value?");
                }
                
                Assignment* assignment = new Assignment();
                assignment->name = name;
                assignment->left = funcCall;
                assignment->value = (Expression*)parseExpression();
                assignment->nodeType = NodeType::Assignment;
                assignment->token = idToken;
                assignment->property = nullptr;

                if (current().type == TokenType::SemiColon)
                    advance();

                return assignment;
            }

            if (current().type == TokenType::SemiColon)
                advance();

            return funcCall;
        }

        identifier->property = (Expression*)parseDotAccess();

        if (match(TokenType::Assign)) {
            Assignment* assignment = new Assignment();
            assignment->name = name;
            assignment->left = identifier;
            assignment->value = (Expression*)parseExpression();
            assignment->nodeType = NodeType::Assignment;
            assignment->token = idToken;
            assignment->property = nullptr;

            if (current().type == TokenType::SemiColon)
                advance();

            return assignment;
        }

        if (current().type == TokenType::SemiColon)
            advance();

        return identifier;
    }

    // if (match(TokenType::Dollar)) {
    //     if (match(TokenType::LCurly)) {
    //         auto expr = parseExpression();
    //         if (!match(TokenType::RCurly))
    //             throw std::runtime_error("Expected '}'");
    //         return expr;
    //     }
    // }

    if (match(TokenType::LParen)) {
        Expression* expr = (Expression*)parseExpression();
        if (!match(TokenType::RParen))
            throw std::runtime_error("Expected ')'");

        expr->property = (Expression*)parseDotAccess();

        if (current().type == TokenType::SemiColon)
            advance();
        return expr;
    }

    if (current().type == TokenType::EndOfFile) {
        return nullptr; // End of file reached
    }

    // print wrong token
    std::cerr << "Unexpected token in expression: " << current().value << std::endl;
    std::cerr << "Current token type: " << static_cast<int>(current().type) << std::endl;
    throw std::runtime_error("Unexpected token in expression");
}