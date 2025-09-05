#include "runtime/types/MSFunction.h"
#include "runtime/interpreter.h"

MSFunction::MSFunction(FunctionDeclaration* funcNode, MSObject* boundThis):
    funcNode(funcNode), boundThis(boundThis) {}

MSFunction::MSFunction(FunctionDeclaration* funcNode):
    funcNode(funcNode), boundThis(nullptr) {}

MSFunction::~MSFunction() {}

MSValue* MSFunction::call(Interpreter* mango, std::vector<MSValue*> args) {
    std::vector<FunctionParameters> params = funcNode->parameters;
    std::vector<Statement*> body = funcNode->body->statements;

    size_t argCount = args.size() > params.size() ? params.size() : args.size();
    closure = new MSScope(mango->getCurrentScope());

    for (size_t i = 0; i < argCount; i++) {
        closure->define(params[i].parameter, args[i]);
    }

    if (isMethod()) {
        closure->define("this", new MSValue(MSValueType::OBJECT, boundThis));
    }

    MSScope* previousScope = mango->getCurrentScope();
    mango->setCurrentScope(closure);

    MSValue* returnValue = mango->interpretBlock((Node*)funcNode->body, { .objParent = nullptr, .boundThis = boundThis });

    mango->setCurrentScope(previousScope);
    return returnValue;
}

MSValue* MSFunction::call(Interpreter* mango, std::vector<Expression*> args) {
    std::vector<MSValue*> evaluatedArgs = {};
    for (Expression* expr : args) {
        evaluatedArgs.push_back(mango->interpret(expr));
    }
    return call(mango, evaluatedArgs);
}

MSValue* MSFunction::operator() (Interpreter* mango, std::vector<MSValue*> args) {
    return call(mango, args);
}

MSValue* MSFunction::operator() (Interpreter* mango, std::vector<Expression*> args) {
    return call(mango, args);
}

MSObject* MSFunction::getBoundThis() {
    return boundThis;
}

bool MSFunction::isMethod() {
    return boundThis != nullptr;
}

FunctionDeclaration* MSFunction::getFuncNode() {
    return funcNode;
}

MSScope* MSFunction::getClosure() {
    return closure;
}