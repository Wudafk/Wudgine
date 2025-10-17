#include <iostream>
#include <string>
#include <memory>
#include <sstream>
#include "DI/DIContainer.hpp"

namespace Test_ResolveDependencies {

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

        CONSTRUCTOR_ARGS_NEW(Test_ResolveDependencies::Logger, std::stringstream&);
        explicit Logger(std::stringstream& ss) : logStream(ss) {
            logStream << "Logger created." << std::endl;
        }
    };

    class Service {
    public:
        std::shared_ptr<ClassWithoutDependencies> dep1;
        std::shared_ptr<Logger> dep2;

        CONSTRUCTOR_ARGS_NEW(Test_ResolveDependencies::Service, Test_ResolveDependencies::ClassWithoutDependencies, Test_ResolveDependencies::Logger);
        explicit Service(std::shared_ptr<ClassWithoutDependencies> p_dep1, std::shared_ptr<Logger> p_dep2)
                : dep1(p_dep1), dep2(p_dep2) {
            dep2->logStream << "Service created with dependencies." << std::endl;
        }
    };

    class ServiceWithExtraArg {
    public:
        std::string message;
        int value;
        std::shared_ptr<Logger> logger;

        CONSTRUCTOR_ARGS_NEW(Test_ResolveDependencies::ServiceWithExtraArg, Test_ResolveDependencies::Logger);
        explicit ServiceWithExtraArg(std::shared_ptr<Logger> p_logger, const std::string& p_message, int p_value)
                : message(p_message), value(p_value), logger(p_logger) {
            logger->logStream << "ServiceWithExtraArg created with message '" << message << "' and value " << value << "." << std::endl;
        }
    };

    void run() {
        Wu::DI::DIContainer container;
        std::shared_ptr<std::stringstream> logStream = std::make_shared<std::stringstream>();

        // Регистрируем базовые зависимости
        container.Register(std::make_shared<ClassWithoutDependencies>());
        container.Register(logStream);
        container.Register(std::make_shared<Logger>(*logStream.get()));

        // --- Тест 1: Автоматическое разрешение зависимостей ---
        do_test("ResolveAndConstruct a class with dependencies", [&]() {
            // ✅ Вместо manual register, let the container do the work
            auto serviceInstance = container.ResolveAndConstruct<Service>();

            DEBUG::Assert(serviceInstance != nullptr);
            DEBUG::Assert(serviceInstance->dep1 != nullptr);
            DEBUG::Assert(serviceInstance->dep2 != nullptr);
            DEBUG::Assert(logStream->str().find("Service created with dependencies.") != std::string::npos);
        });

        // --- Тест 2: Разрешение зависимостей + дополнительные аргументы ---
        do_test("ResolveAndConstruct with extra, non-DI arguments", [&]() {
            // ✅ Container provides Logger, we provide the string and int
            auto serviceWithExtraArg = container.ResolveAndConstruct<ServiceWithExtraArg>("Custom message", 42);

            DEBUG::Assert(serviceWithExtraArg != nullptr);
            DEBUG::Assert(serviceWithExtraArg->logger != nullptr);
            DEBUG::Assert(serviceWithExtraArg->message == "Custom message");
            DEBUG::Assert(serviceWithExtraArg->value == 42);
            DEBUG::Assert(logStream->str().find("ServiceWithExtraArg created with message 'Custom message' and value 42.") != std::string::npos);
        });

        // --- Тест 3: Проверка на незарегистрированную зависимость ---
        do_test("Attempt to get an unregistered dependency (should return nullptr)", [&]() {
            auto unregisteredInstance = container.get<int>();
            DEBUG::Assert(unregisteredInstance == nullptr);
        });

        std::cout << "\nAll DI tests passed successfully!" << std::endl;
    }

}
