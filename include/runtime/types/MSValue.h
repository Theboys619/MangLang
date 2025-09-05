#pragma once
#include "common.h"

class MSObject;
class MSClass;
class MSFunction;
class MSValue;

class Interpreter;

typedef std::function<MSValue* (Interpreter* mango, std::vector<MSValue*>)> NativeFunction;

enum class MSValueType {
    NUMBER,
    STRING,
    BOOLEAN,
    OBJECT,
    CLASS,
    FUNCTION,
    NATIVE_FUNCTION,
    NULLTYPE
};

class MSValue {
    private:
        MSValueType type;
        void* value;

        NativeFunction nativeFunc;

        ~MSValue();
    public:
        MSValue(MSValueType type, void* value);
        MSValue(NativeFunction func);

        int toInt();
        double toDouble();
        std::string toString();
        bool toBool();
        MSObject* toObject();
        MSClass* toClass();
        MSFunction* toFunction();

        MSValue* operator+(MSValue* other);
        MSValue* operator-(MSValue* other);
        MSValue* operator*(MSValue* other);
        MSValue* operator/(MSValue* other);
        MSValue* operator%(MSValue* other);

        MSValue* operator==(MSValue* other);
        MSValue* operator!=(MSValue* other);

        MSValue* operator<(MSValue* other);
        MSValue* operator<=(MSValue* other);
        MSValue* operator>(MSValue* other);
        MSValue* operator>=(MSValue* other);
        
        MSValue* operator&&(MSValue* other);
        MSValue* operator||(MSValue* other);

        MSValue* operator-();
        MSValue* operator!();

        MSValueType getType();
        void* getValue();
};