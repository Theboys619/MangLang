#include "interpreter.h"
namespace fs = std::filesystem;
SubscriptInfo Interpreter::interpretAccess(Node* node, MSObjectContextInfo ctx) {
    SubscriptInfo info;

    if (!node->propertyIsSubscript) {
        if (ctx.objParent == nullptr || ctx.objParent->getType() != MSValueType::OBJECT) {
            throw std::runtime_error("TypeError: Cannot access property of non-object");
        }

        if (node->nodeType == NodeType::Identifier) { // this.data
            Identifier* ident = static_cast<Identifier*>(node);
            std::string name = ident->name;

            if (node->property != nullptr) {
                info = interpretAccess(node->property, { .objParent = ctx.objParent, .boundThis = ctx.boundThis });
            } else {
                info.value = ctx.objParent->toObject()->getProperty(name);
                info.propertyName = new MSValue(MSValueType::STRING, new std::string(name));
                info.objParent = ctx.objParent;
            }
        } else if (node->nodeType == NodeType::FunctionCall) { // this.getData();
            MSValue* returnValue = interpretFunctionCall(node, { .objParent = ctx.objParent, .boundThis = ctx.boundThis });

            if (node->property != nullptr) {
                info = interpretAccess(node->property, { .objParent = returnValue, .boundThis = ctx.boundThis });
                return info;
            }

            info.value = returnValue;
            info.propertyName = new MSValue(MSValueType::STRING, new std::string(((Identifier*)((FunctionCall*)node)->callee)->name));
            info.objParent = ctx.objParent;
        } else if (node->nodeType == NodeType::Assignment) {
            Assignment* assign = static_cast<Assignment*>(node);

            if (assign->left->nodeType == NodeType::FunctionCall) { // this.getData()["key"] = value;
                FunctionCall* funcCall = static_cast<FunctionCall*>(assign->left);
                if (funcCall->callee->nodeType != NodeType::Identifier) {
                    throw std::runtime_error("TypeError: Invalid assignment target");
                }
                Identifier* ident = static_cast<Identifier*>(funcCall->callee);
                std::string name = ident->name;

                MSValue* objParent = interpretFunctionCall(funcCall, { .objParent = ctx.objParent, .boundThis = ctx.boundThis });

                if (objParent->getType() != MSValueType::OBJECT) {
                    throw std::runtime_error("TypeError: Cannot set property on non-object");
                }

                MSValue* propertyName = interpret(funcCall->property, { .objParent = nullptr, .boundThis = ctx.boundThis });

                info.objParent = objParent;
                info.propertyName = propertyName;
                
                MSValue* assignedValue = interpret(assign->value, { .objParent = nullptr, .boundThis = ctx.boundThis });
                objParent->toObject()->setProperty(propertyName->toString(), assignedValue);
                info.value = assignedValue;
                return info;
            } else if (assign->left->nodeType != NodeType::Identifier) {
                throw std::runtime_error("TypeError: Invalid assignment target");
            }

            // this.data = value;

            Identifier* ident = static_cast<Identifier*>(assign->left);
            std::string name = ident->name;

            MSValue* assignedValue = interpret(assign->value, { .objParent = nullptr, .boundThis = ctx.boundThis });

            // TODO: CONTINUE HERE
            // Implement nested subscripts in parser

            ctx.objParent->toObject()->setProperty(name, assignedValue);
            info.value = assignedValue;
            info.propertyName = new MSValue(MSValueType::STRING, new std::string(name));
            info.objParent = ctx.objParent;
        } else {
            throw std::runtime_error("TypeError: Invalid property access");
        }

        return info;
    }
    
    info.objParent = ctx.objParent;
    info.propertyName = interpret(node, { .objParent = nullptr, .boundThis = ctx.boundThis });
    info.value = ctx.objParent->toObject()->getProperty(info.propertyName->toString());

    return info;
}

MSValue* Interpreter::interpretBinaryOp(Node* node, MSObjectContextInfo ctx) {

}
MSValue* Interpreter::interpretUnaryOp(Node* node, MSObjectContextInfo ctx) {

}

MSValue* Interpreter::interpretIdentifier(Node* node, MSObjectContextInfo ctx) {
    Identifier* ident = static_cast<Identifier*>(node);
    std::string name = ident->token.value;

    MSValue* value = nullptr;

    if (ctx.objParent != nullptr) {
        value = ctx.objParent->toObject()->getProperty(name);
    } else if (currentScope->hasVariable(name)) {
        value = currentScope->resolve(name);
    } else if (ctx.boundThis != nullptr && ctx.boundThis->hasProperty(name)) {
        value = ctx.boundThis->getProperty(name);
    } else {
        throw std::runtime_error("NameError: Variable '" + name + "' is not defined");
    }

    if (ident->property != nullptr) {
        SubscriptInfo subscriptInfo = interpretAccess(ident->property, { .objParent = value, .boundThis = ctx.boundThis });
        
        value = subscriptInfo.value;
    }

    return value;
}
MSValue* Interpreter::interpretLiteral(Node* node, MSObjectContextInfo ctx) {

}

MSValue* Interpreter::interpretIf(Node* node, MSObjectContextInfo ctx) {

}

MSValue* Interpreter::interpretFor(Node* node, MSObjectContextInfo ctx) {

}
MSValue* Interpreter::interpretWhile(Node* node, MSObjectContextInfo ctx) {

}

MSValue* Interpreter::interpretForVariable(Node* node, MSObjectContextInfo ctx) {

}

MSValue* Interpreter::interpretVariable(Node* node, MSObjectContextInfo ctx) {
    VariableDeclaration* varDecl = static_cast<VariableDeclaration*>(node);
    std::string name = varDecl->name;

    if (ctx.boundThis != nullptr) {
        if (ctx.boundThis->hasProperty(name)) {
            throw std::runtime_error("NameError: Property '" + name + "' is already defined in this object");
        }
    }
    if (currentScope->hasVariable(name)) {
        throw std::runtime_error("NameError: Variable '" + name + "' is already defined in this scope");
    }

    MSValue* value = nullptr;
    if (varDecl->initializer != nullptr) {
        value = interpret(varDecl->initializer, ctx);
    } else {
        value = new MSValue(MSValueType::NULLTYPE, nullptr);
    }

    currentScope->define(name, value);

    return value;
}

MSValue* Interpreter::interpretAssign(Node* node, MSObjectContextInfo ctx) {
    Assignment* assign = static_cast<Assignment*>(node);
    std::string name = assign->name;

    MSValue* value = interpret(assign->value, ctx);

    if (ctx.objParent != nullptr) {
        ctx.objParent->toObject()->setProperty(name, value);
        return value;
    }

    if (currentScope->hasVariable(name)) {
        currentScope->resolve(name);
        currentScope->define(name, value);
        return value;
    } else if (ctx.boundThis != nullptr && ctx.boundThis->hasProperty(name)) {
        ctx.boundThis->setProperty(name, value);
        return value;
    } else {
        throw std::runtime_error("NameError: Variable '" + name + "' is not defined");
    }
}

MSValue* Interpreter::interpretClass(Node* node, MSObjectContextInfo ctx) {

}

MSValue* Interpreter::interpretFunction(Node* node, MSObjectContextInfo ctx) {

}
MSValue* Interpreter::interpretFunctionCall(Node* node, MSObjectContextInfo ctx) {

}
MSValue* Interpreter::interpretNativeFunctionCall(Node* node, MSObjectContextInfo ctx) {

}
MSValue* Interpreter::interpretReturn(Node* node, MSObjectContextInfo ctx) {
    ReturnStatement* returnStmt = static_cast<ReturnStatement*>(node);
    MSValue* returnValue = nullptr;

    if (returnStmt->value != nullptr) {
        returnValue = interpret(returnStmt->value, ctx);
    } else {
        returnValue = new MSValue(MSValueType::NULLTYPE, nullptr);
    }

    currentScope->setReturned(true);
    return returnValue;
}

MSValue* Interpreter::interpretBlock(Node* block, MSObjectContextInfo ctx) {
    MSValue* result = nullptr;
    Block* blk = static_cast<Block*>(block);

    for (Node* stmt : blk->statements) {
        result = interpret(stmt, ctx);

        if (currentScope->hasReturned()) {
            break;
        }
    }

    return result;
}

MSValue* Interpreter::interpret(Node* root, MSObjectContextInfo ctx) {
    switch (root->nodeType) {
        case NodeType::BinaryOp:
            return interpretBinaryOp(root, ctx);
        case NodeType::UnaryOp:
            return interpretUnaryOp(root, ctx);
        case NodeType::Identifier:
            return interpretIdentifier(root, ctx);
        case NodeType::Literal:
            return interpretLiteral(root, ctx);
        case NodeType::IfStatement:
            return interpretIf(root, ctx);
        case NodeType::ForStatement:
            return interpretFor(root, ctx);
        case NodeType::WhileStatement:
            return interpretWhile(root, ctx);
        case NodeType::VariableDeclaration:
            return interpretVariable(root, ctx);
        case NodeType::Assignment:
            return interpretAssign(root, ctx);
        case NodeType::Class:
            return interpretClass(root, ctx);
        case NodeType::FunctionDeclaration:
            return interpretFunction(root, ctx);
        case NodeType::FunctionCall:
            return interpretFunctionCall(root, ctx);
        case NodeType::ExpressionStatement:
            return interpretFunctionCall(root, ctx);
        case NodeType::MCCommand:
            return interpretNativeFunctionCall(root, ctx);
        case NodeType::ReturnStatement:
            return interpretReturn(root, ctx);
        case NodeType::Block:
            return interpretBlock(root, ctx);
        default:
            throw std::runtime_error("InterpreterError: Unknown node type");
    }
}

void Interpreter::bindFunction(const std::string& name, NativeFunction func) {
    globalScope->define(name, new MSValue(func));
}

void Interpreter::interpretBuiltIns() {
    isInBuiltinCtx = true;

    interpretFile("./src/builtin/classes.ms");

    isInBuiltinCtx = false;
}

MSValue* Interpreter::interpretString(std::string code, const std::string& filename) {
    // Initialize global scope
    currentScope = globalScope;

    Lexer lexer = Lexer();
    lexer.filename = filename;

    std::vector<Token> tokens = lexer.tokenize(code);

    // for (const auto& token : tokens) {
    //     std::cout << token.value << std::endl;
    // }

    Parser parser = Parser(tokens);

    Node* ast = parser.parse();

    // ast->print();

    if (!isInBuiltinCtx)
        interpretBuiltIns();

    // Start interpreting from the root node
    return interpretBlock(ast);
}

MSValue* Interpreter::interpretFile(std::string filename) {
    fs::path filePath = std::filesystem::absolute(filename);
}