#include <iostream>
#include <string>
#include <memory>
#include <sstream>
#include "DI/DIContainer.hpp"

namespace Test_DI {

    void do_test(const std::string& p_testName, std::function<void()> p_testFunc) {
        std::cout << "\nRunning test: " << p_testName << "..." << std::endl;
        p_testFunc();
        std::cout << "Test '" << p_testName << "' passed!" << std::endl;
    }

    class ClassWithoutDependencies {
    public:
        std::string message = "Hello from ClassWithoutDependencies";
    };

    class Logger {
    public:
        std::stringstream& logStream;

        CONSTRUCTOR_ARGS_NEW(Test_DI::Logger, std::stringstream&);
        explicit Logger(std::stringstream& ss) : logStream(ss) {
            logStream << "Logger created." << std::endl;
        }
    };

    class Service {
    public:
        std::shared_ptr<ClassWithoutDependencies> dep1;
        std::shared_ptr<Logger> dep2;

        CONSTRUCTOR_ARGS_NEW(Test_DI::Service, std::shared_ptr<Test_DI::ClassWithoutDependencies>, std::shared_ptr<Test_DI::Logger>);
        explicit Service(std::shared_ptr<ClassWithoutDependencies> p_dep1, std::shared_ptr<Logger> p_dep2)
                : dep1(p_dep1), dep2(p_dep2) {
            dep2->logStream << "Service created with dependencies." << std::endl;
        }
    };

    void run() {
        Wu::DI::DIContainer container;
        std::stringstream logStream;

        do_test("Register and resolve a simple class", [&]() {
            container.Register(std::make_shared<ClassWithoutDependencies>());
            auto instance = container.get<ClassWithoutDependencies>();
            DEBUG::Assert(instance != nullptr);
            DEBUG::Assert(instance->message == "Hello from ClassWithoutDependencies");
        });

        do_test("Resolve a class with a single dependency", [&]() {
            container.Register(std::make_shared<Logger>(logStream));
            auto loggerInstance = container.get<Logger>();
            DEBUG::Assert(loggerInstance != nullptr);
            DEBUG::Assert(logStream.str().find("Logger created.") != std::string::npos);
        });

        do_test("Resolve a class with multiple dependencies", [&]() {
            container.Register(std::make_shared<Service>(
                    container.get<ClassWithoutDependencies>(),
                    container.get<Logger>()
            ));
            auto serviceInstance = container.get<Service>();
            DEBUG::Assert(serviceInstance != nullptr);
            DEBUG::Assert(serviceInstance->dep1 != nullptr);
            DEBUG::Assert(serviceInstance->dep2 != nullptr);
            DEBUG::Assert(logStream.str().find("Service created with dependencies.") != std::string::npos);
        });

        do_test("Attempt to tryGet an unregistered dependency (should return nullptr)", [&]() {
            auto unregisteredInstance = container.get<int>();
            DEBUG::Assert(unregisteredInstance == nullptr);
            std::cout << "Successfully returned nullptr for unregistered type." << std::endl;
        });
    }

}
