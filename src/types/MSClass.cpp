#include "runtime/types/MSClass.h"
#include "runtime/interpreter.h"

MSClass::MSClass(const std::string& name, MSClass* superClass, Class* classNode) : name(name), superClass(superClass), classNode(classNode) {
    properties = std::unordered_map<std::string, MSValue*>();
}

MSClass::MSClass(const std::string& name, Class* classNode) : name(name), superClass(nullptr), classNode(classNode) {
    properties = std::unordered_map<std::string, MSValue*>();
}

MSClass::MSClass(const std::string& name, MSClass* superClass) : name(name), superClass(superClass), classNode(nullptr) {
    properties = std::unordered_map<std::string, MSValue*>();
}

MSClass::MSClass(const std::string& name) : name(name), superClass(nullptr), classNode(nullptr) {
    properties = std::unordered_map<std::string, MSValue*>();
}

MSClass::~MSClass() {}

std::string MSClass::getName() {
    return name;
}

MSClass* MSClass::getSuperClass() {
    return superClass;
}

MSObject* MSClass::createObject() {
    MSObject* obj = new MSObject();
    
    std::vector<std::string> props = classNode->properties;
    std::vector<FunctionDeclaration*> methods = classNode->methods;

    for (const std::string& prop : props) {
        obj->setProperty(prop, new MSValue(MSValueType::NULLTYPE, nullptr));
    }

    for (FunctionDeclaration* method : methods) {
        MSFunction* func = new MSFunction(method, obj);
        obj->setProperty(method->name, new MSValue(MSValueType::FUNCTION, func));
    }

    return obj;
}

MSValue* MSClass::instantiate(Interpreter* mango, std::vector<MSValue*> args) {
    MSObject* instance = createObject();
    
    MSFunction* constructor = instance->getProperty(name)->toFunction();

    constructor->call(mango, args);
    return new MSValue(MSValueType::OBJECT, instance);
}

void MSClass::setProperty(const std::string& name, MSValue* value) {
    properties[name] = value;
}

MSValue* MSClass::getProperty(const std::string& name) {
    auto it = properties.find(name);
    if (it != properties.end()) {
        return it->second;
    }
    return nullptr;
}

bool MSClass::hasProperty(const std::string& name) {
    return properties.find(name) != properties.end();
}

void MSClass::setProperties(const std::unordered_map<std::string, MSValue*>& props) {
    for (const auto& pair : props) {
        setProperty(pair.first, pair.second);
    }
}