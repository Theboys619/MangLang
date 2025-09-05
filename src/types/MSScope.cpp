#include "runtime/types/MSScope.h"

MSScope::MSScope(MSScope* parent) : parent(parent) {
    variables = std::unordered_map<std::string, MSValue*>();
    returned = false;
}

MSScope::~MSScope() {}

bool MSScope::hasReturned() {
    return returned;
}

void MSScope::setReturned(bool val) {
    returned = val;
}

std::unordered_map<std::string, MSValue*> MSScope::getVariables() {
    return variables;
}

bool MSScope::hasVariable(const std::string& name) {
    return variables.find(name) != variables.end();
}

MSValue* MSScope::define(const std::string& name, MSValue* value) {
    variables[name] = value;
    return value;
}

MSValue* MSScope::resolve(const std::string& name) {
    if (hasVariable(name)) {
        return variables[name];
    } else if (parent != nullptr) {
        return parent->resolve(name);
    } else {
        throw std::runtime_error("NameError: Variable '" + name + "' is not defined");
    }
}

MSScope* MSScope::resolveScope(const std::string& name) {
    if (hasVariable(name)) {
        return this;
    } else if (parent != nullptr) {
        return parent->resolveScope(name);
    } else {
        throw std::runtime_error("NameError: Variable '" + name + "' is not defined");
    }
}

MSScope* MSScope::setParent(MSScope* p) {
    parent = p;
    return this;
}

MSScope* MSScope::getParent() {
    return parent;
}