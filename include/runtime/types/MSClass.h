#pragma once
#include "common.h"
#include "ast.h"

#include "MSValue.h"
#include "MSObject.h"

class Interpreter;

class MSClass {
    private:
        std::string name;
        MSClass* superClass;
        std::unordered_map<std::string, MSValue*> properties;

        Class* classNode;

        MSClass(const std::string& name, MSClass* superClass, Class* classNode);
        MSClass(const std::string& name, Class* classNode);

    public:
        MSClass(const std::string& name, MSClass* superClass);
        MSClass(const std::string& name);
        ~MSClass();

        std::string getName();
        MSClass* getSuperClass();

        MSObject* createObject();
        MSValue* instantiate(Interpreter* mango, std::vector<MSValue*> args);

        void setProperty(const std::string& name, MSValue* value);
        MSValue* getProperty(const std::string& name);

        bool hasProperty(const std::string& name);
        void setProperties(const std::unordered_map<std::string, MSValue*>& props);
};