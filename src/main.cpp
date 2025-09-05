#include <iostream>
#include "interpreter.h"

int main(int argc, char** argv) {
    if (argc > 1) {
        std::string filename = argv[1];
        // Load and interpret the file

        Interpreter interpreter = Interpreter();

        MSObject* obj = new MSObject();
        MSObject* obj2 = new MSObject();

        obj2->setProperty("tests", new MSValue("This is a test"));
        obj2->setProperty("testCool", new MSValue(static_cast<NativeFunction>([](Interpreter* mango, std::vector<MSValue*> args) {
            return new MSValue("Called!");
        })));

        obj->setProperty("name", new MSValue("Mango"));
        obj->setProperty("version", new MSValue(1.0));
        obj->setProperty("author", new MSValue("Your Name"));
        obj->setProperty("test", new MSValue([obj2](Interpreter* mango, std::vector<MSValue*> args) {
            return new MSValue(obj2);
        }));

        interpreter.getGlobalScope()->define("info", new MSValue(obj));

        interpreter.bindFunction("log", [](Interpreter* mango, std::vector<MSValue*> args) {
            for (const auto& arg : args) {
                if (arg->isObject()) {
                    MSObject* obj = arg->toObject();
                    if (obj->hasProperty("length")) {
                        int length = obj->getProperty("length")->toNumber();

                        for (int i = 0 ; i < length; i++) {
                            std::cout << obj->getProperty(std::to_string((double)i))->toString();
                        }

                        std::cout << " ";
                        continue;
                    }
                }
                std::cout << arg->toString() << " ";
            }
            std::cout << std::endl;
            return new MSValue();
        });

        interpreter.interpretFile(filename);
    } else {
        // Start REPL

    }
    return 0;
}