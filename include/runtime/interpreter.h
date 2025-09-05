#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "common.h"
#include "parser.h"

#include "types/MSValue.h"
#include "types/MSObject.h"
#include "types/MSClass.h"
#include "types/MSScope.h"
#include "types/MSFunction.h"

struct MSObjectContextInfo {
    MSValue* objParent;
    MSObject* boundThis;
};

struct SubscriptInfo {
    MSValue* value;
    MSValue* propertyName;
    MSValue* objParent;
};

class Interpreter {
private:
    MSScope* globalScope;
    MSScope* currentScope;

    bool isInBuiltinCtx;

public:
    Interpreter();
    ~Interpreter();

    MSScope* getGlobalScope();
    MSScope* getCurrentScope();
    void setCurrentScope(MSScope* scope);
    void bindFunction(const std::string& name, NativeFunction func);
    MSValue* interpretString(std::string code, const std::string& filename = "<stdin>");
    MSValue* interpretFile(std::string filename);

private:
    SubscriptInfo interpretAccess        (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });

    MSValue* interpretBinaryOp              (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });
    MSValue* interpretUnaryOp               (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });

    MSValue* interpretIdentifier            (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });
    MSValue* interpretLiteral               (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });

    MSValue* interpretIf                    (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });

    MSValue* interpretFor                   (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });
    MSValue* interpretWhile                 (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });
    
    MSValue* interpretForVariable           (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });

    MSValue* interpretVariable              (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });
    MSValue* interpretAssign                (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });
    
    MSValue* interpretClass                 (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });

    MSValue* interpretFunction              (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });
    MSValue* interpretFunctionCall          (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });
    MSValue* interpretNativeFunctionCall    (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });
    MSValue* interpretReturn                (Node* node, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });
    // MSValue* interpretImport(Node* node);
    // MSValue* interpretExport(Node* node);
    MSValue* interpretBlock                 (Node* block, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });

    void interpretBuiltIns();
    
    MSValue* interpret                      (Node* root, MSObjectContextInfo ctx = { .objParent = nullptr, .boundThis = nullptr });

    friend class MSFunction;
    friend class MSClass;
    friend class MSScope;
};

#endif // INTERPRETER_H