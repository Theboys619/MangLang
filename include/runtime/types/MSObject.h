#pragma once
#include "common.h"

#include "MSValue.h"

class MSObject {
    private:
        std::unordered_map<std::string, MSValue*> properties;

    public:
        MSObject();
        ~MSObject();

        void setProperty(const std::string& name, MSValue* value);
        MSValue* getProperty(const std::string& name);
        bool hasProperty(const std::string& name);
        void setProperties(const std::unordered_map<std::string, MSValue*>& props);
        void setProperties(MSObject* obj);
};