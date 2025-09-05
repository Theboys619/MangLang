#pragma once
#include "common.h"
#include "ast.h"

#include "MSValue.h"
#include "MSObject.h"
#include "MSScope.h"

class Interpreter;

class MSFunction {
    private:
        FunctionDeclaration* funcNode;
        MSScope* closure;
        MSObject* boundThis;

        MSObject* setBoundThis(MSObject* obj);

    public:
        MSFunction(FunctionDeclaration* funcNode, MSObject* boundThis);
        MSFunction(FunctionDeclaration* funcNode);
        ~MSFunction();

        MSValue* call(Interpreter* mango, std::vector<MSValue*> args);
        MSValue* call(Interpreter* mango, std::vector<Expression*> args);
        MSValue* operator() (Interpreter* mango, std::vector<MSValue*> args);
        MSValue* operator() (Interpreter* mango, std::vector<Expression*> args);

        MSObject* getBoundThis();
        bool isMethod();

        FunctionDeclaration* getFuncNode();
        MSScope* getClosure();

    friend class Interpreter;
    friend class MSClass;
};