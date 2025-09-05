#pragma once
#include "common.h"
#include "ast.h"

#include "MSValue.h"

class Interpreter;

class MSScope {
    private:
        std::unordered_map<std::string, MSValue*> variables;
        MSScope* parent;

        bool returned;

        MSScope* setParent(MSScope* p);
        void setReturned(bool val);

    public:
        MSScope(MSScope* parent = nullptr);
        ~MSScope();

        MSValue* define(const std::string& name, MSValue* value);
        MSValue* resolve(const std::string& name);

        bool hasVariable(const std::string& name);

        MSScope* getParent();
        MSScope* resolveScope(const std::string& name);

        std::unordered_map<std::string, MSValue*> getVariables();

        bool hasReturned();

    friend class Interpreter;
};