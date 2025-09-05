#include "runtime/types/MSValue.h"

MSValue::MSValue(MSValueType type, void* value) : type(type), value(value) {}
MSValue::MSValue(NativeFunction func) : type(MSValueType::NATIVE_FUNCTION), value(nullptr), nativeFunc(func) {}
MSValue::~MSValue() {}

int MSValue::toInt() {
    if (type != MSValueType::NUMBER) {
        throw std::runtime_error("TypeError: Value is not a number");
    }
    return static_cast<int>(*(double*)value);
}

double MSValue::toDouble() {
    if (type != MSValueType::NUMBER) {
        throw std::runtime_error("TypeError: Value is not a number");
    }
    return *(double*)value;
}

std::string MSValue::toString() {
    if (type != MSValueType::STRING) {
        throw std::runtime_error("TypeError: Value is not a string");
    }
    return *(std::string*)value;
}

bool MSValue::toBool() {
    if (type == MSValueType::NULLTYPE) {
        return false;
    }

    if (type != MSValueType::BOOLEAN) {
        throw std::runtime_error("TypeError: Value is not a boolean");
    }
    return *(bool*)value;
}

MSObject* MSValue::toObject() {
    if (type != MSValueType::OBJECT) {
        throw std::runtime_error("TypeError: Value is not an object");
    }
    return static_cast<MSObject*>(value);
}

MSClass* MSValue::toClass() {
    if (type != MSValueType::CLASS) {
        throw std::runtime_error("TypeError: Value is not a class");
    }
    return static_cast<MSClass*>(value);
}

MSFunction* MSValue::toFunction() {
    if (type != MSValueType::FUNCTION) {
        throw std::runtime_error("TypeError: Value is not a function");
    }
    return static_cast<MSFunction*>(value);
}

MSValueType MSValue::getType() {
    return type;
}

void* MSValue::getValue() {
    return value;
}

MSValue* MSValue::operator+(MSValue* other) {
    if (type == MSValueType::NUMBER && other->type == MSValueType::NUMBER) {
        double result = this->toDouble() + other->toDouble();
        return new MSValue(MSValueType::NUMBER, new double(result));
    } else if (type == MSValueType::STRING && other->type == MSValueType::STRING) {
        std::string result = this->toString() + other->toString();
        return new MSValue(MSValueType::STRING, new std::string(result));
    } else if (type == MSValueType::STRING && other->type == MSValueType::NUMBER) {
        std::string result = this->toString() + std::to_string(other->toDouble());
        return new MSValue(MSValueType::STRING, new std::string(result));
    } else if (type == MSValueType::NUMBER && other->type == MSValueType::STRING) {
        std::string result = std::to_string(this->toDouble()) + other->toString();
        return new MSValue(MSValueType::STRING, new std::string(result));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand types for +");
    }
}

MSValue* MSValue::operator-(MSValue* other) {
    if (type == MSValueType::NUMBER && other->type == MSValueType::NUMBER) {
        double result = this->toDouble() - other->toDouble();
        return new MSValue(MSValueType::NUMBER, new double(result));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand types for -");
    }
}

MSValue* MSValue::operator*(MSValue* other) {
    if (type == MSValueType::NUMBER && other->type == MSValueType::NUMBER) {
        double result = this->toDouble() * other->toDouble();
        return new MSValue(MSValueType::NUMBER, new double(result));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand types for *");
    }
}

MSValue* MSValue::operator/(MSValue* other) {
    if (type == MSValueType::NUMBER && other->type == MSValueType::NUMBER) {
        if (other->toDouble() == 0) {
            throw std::runtime_error("ZeroDivisionError: Division by zero");
        }
        double result = this->toDouble() / other->toDouble();
        return new MSValue(MSValueType::NUMBER, new double(result));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand types for /");
    }
}

MSValue* MSValue::operator%(MSValue* other) {
    if (type == MSValueType::NUMBER && other->type == MSValueType::NUMBER) {
        int result = this->toInt() % other->toInt();
        return new MSValue(MSValueType::NUMBER, new double(result));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand types for %");
    }
}

MSValue* MSValue::operator==(MSValue* other) {
    if (type != other->type) {
        return new MSValue(MSValueType::BOOLEAN, new bool(false));
    }

    switch (type) {
        case MSValueType::NUMBER:
            return new MSValue(MSValueType::BOOLEAN, new bool(this->toDouble() == other->toDouble()));
        case MSValueType::STRING:
            return new MSValue(MSValueType::BOOLEAN, new bool(this->toString() == other->toString()));
        case MSValueType::BOOLEAN:
            return new MSValue(MSValueType::BOOLEAN, new bool(this->toBool() == other->toBool()));
        case MSValueType::NULLTYPE:
            return new MSValue(MSValueType::BOOLEAN, new bool(true));
        default:
            throw std::runtime_error("TypeError: Unsupported operand types for ==");
    }
}

MSValue* MSValue::operator!=(MSValue* other) {
    MSValue* eqResult = (*this == other);
    bool neq = !eqResult->toBool();
    delete eqResult;
    return new MSValue(MSValueType::BOOLEAN, new bool(neq));
}

MSValue* MSValue::operator<(MSValue* other) {
    if (type == MSValueType::NUMBER && other->type == MSValueType::NUMBER) {
        return new MSValue(MSValueType::BOOLEAN, new bool(this->toDouble() < other->toDouble()));
    } else if (type == MSValueType::STRING && other->type == MSValueType::STRING) {
        return new MSValue(MSValueType::BOOLEAN, new bool(this->toString() < other->toString()));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand types for <");
    }
}

MSValue* MSValue::operator<=(MSValue* other) {
    if (type == MSValueType::NUMBER && other->type == MSValueType::NUMBER) {
        return new MSValue(MSValueType::BOOLEAN, new bool(this->toDouble() <= other->toDouble()));
    } else if (type == MSValueType::STRING && other->type == MSValueType::STRING) {
        return new MSValue(MSValueType::BOOLEAN, new bool(this->toString() <= other->toString()));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand types for <=");
    }
}

MSValue* MSValue::operator>(MSValue* other) {
    if (type == MSValueType::NUMBER && other->type == MSValueType::NUMBER) {
        return new MSValue(MSValueType::BOOLEAN, new bool(this->toDouble() > other->toDouble()));
    } else if (type == MSValueType::STRING && other->type == MSValueType::STRING) {
        return new MSValue(MSValueType::BOOLEAN, new bool(this->toString() > other->toString()));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand types for >");
    }
}

MSValue* MSValue::operator>=(MSValue* other) {
    if (type == MSValueType::NUMBER && other->type == MSValueType::NUMBER) {
        return new MSValue(MSValueType::BOOLEAN, new bool(this->toDouble() >= other->toDouble()));
    } else if (type == MSValueType::STRING && other->type == MSValueType::STRING) {
        return new MSValue(MSValueType::BOOLEAN, new bool(this->toString() >= other->toString()));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand types for >=");
    }
}

MSValue* MSValue::operator&&(MSValue* other) {
    if (type == MSValueType::BOOLEAN && other->type == MSValueType::BOOLEAN) {
        return new MSValue(MSValueType::BOOLEAN, new bool(this->toBool() && other->toBool()));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand types for &&");
    }
}

MSValue* MSValue::operator||(MSValue* other) {
    if (type == MSValueType::BOOLEAN && other->type == MSValueType::BOOLEAN) {
        return new MSValue(MSValueType::BOOLEAN, new bool(this->toBool() || other->toBool()));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand types for ||");
    }
}

MSValue* MSValue::operator-() {
    if (type == MSValueType::NUMBER) {
        double result = -this->toDouble();
        return new MSValue(MSValueType::NUMBER, new double(result));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand type for unary -");
    }
}

MSValue* MSValue::operator!() {
    if (type == MSValueType::BOOLEAN) {
        bool result = !this->toBool();
        return new MSValue(MSValueType::BOOLEAN, new bool(result));
    } else {
        throw std::runtime_error("TypeError: Unsupported operand type for unary !");
    }
}