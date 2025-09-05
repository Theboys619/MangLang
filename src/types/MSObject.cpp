#include "runtime/types/MSObject.h"

MSObject::MSObject() {
    properties = std::unordered_map<std::string, MSValue*>();
}
MSObject::~MSObject() {}

void MSObject::setProperty(const std::string& name, MSValue* value) {
    properties[name] = value;
}

MSValue* MSObject::getProperty(const std::string& name) {
    if (hasProperty(name)) {
        return properties[name];
    }

    return new MSValue(MSValueType::NULLTYPE, nullptr);
}

bool MSObject::hasProperty(const std::string& name) {
    return properties.find(name) != properties.end();
}

void MSObject::setProperties(const std::unordered_map<std::string, MSValue*>& props) {
    properties = props;
}

void MSObject::setProperties(MSObject* obj) {
    properties = obj->properties;
}