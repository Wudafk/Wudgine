#pragma once

#include <iostream>
#include <cassert>

#include "ECS/SharedComponentManager.hpp"
#include "ECS/api/iSharedComponentData.hpp" // Включаем наш тестовый компонент

namespace Test_SharedComponent {


    // Тестовый компонент, наследующий от iSharedComponentData
    struct TestSharedComponent : public ECS::iSharedComponentData {
        std::string value;

        TestSharedComponent(const std::string &p_value) : value(p_value) {}

        size_t getHash() const override { return std::hash<std::string>{}(value); }

        bool operator==(const iSharedComponentData &other) const override {
            if (const auto *otherComponent = dynamic_cast<const TestSharedComponent *>(&other)) {
                return value == otherComponent->value;
            }
            return false;
        }
    };


    // Вспомогательная функция для тестирования
    void do_test(const std::string &p_testName, std::function<void()> p_testFunc) {
        std::cout << "Running test: " << p_testName << "..." << std::endl;
        p_testFunc();
        std::cout << "Test '" << p_testName << "' passed!" << std::endl;
    }

    int run() {
        ECS::SharedComponentManager sharedComponentManager;

        // --- Тест 1: Добавление нового SharedComponent ---
        do_test("Add new shared component", [&]() {
            size_t hash1 = sharedComponentManager.addSharedComponent<TestSharedComponent>("Value1");
            assert(sharedComponentManager.getSharedComponent(hash1) != nullptr);

            const auto &entry = sharedComponentManager._sharedComponents.at(hash1);
            assert(entry.p_refCount == 1);

            auto *component = dynamic_cast<TestSharedComponent *>(entry.p_data.get());
            assert(component != nullptr);
            assert(component->value == "Value1");
        });

        // --- Тест 2: Добавление существующего SharedComponent (должен увеличиться refCount) ---
        do_test("Add existing shared component", [&]() {
            size_t hash1 = sharedComponentManager.addSharedComponent<TestSharedComponent>("Value1");
            assert(sharedComponentManager.getSharedComponent(hash1) != nullptr);

            const auto &entry = sharedComponentManager._sharedComponents.at(hash1);
            assert(entry.p_refCount == 2); // refCount должен быть равен 2
        });

        // --- Тест 3: Удаление SharedComponent (refCount должен уменьшиться) ---
        do_test("Remove shared component (decrement refCount)", [&]() {
            size_t hash1 = std::hash<std::string>{}("Value1");
            sharedComponentManager.removeSharedComponent(hash1);

            const auto &entry = sharedComponentManager._sharedComponents.at(hash1);
            assert(entry.p_refCount == 1);
        });

        // --- Тест 4: Удаление SharedComponent (удаление из мапы при refCount == 0) ---
        do_test("Remove shared component (remove from map)", [&]() {
            size_t hash1 = std::hash<std::string>{}("Value1");
            sharedComponentManager.removeSharedComponent(hash1);

            // Проверяем, что компонент был удален из мапы
            assert(sharedComponentManager._sharedComponents.find(hash1) ==
                   sharedComponentManager._sharedComponents.end());
        });

        // --- Тест 5: Добавление и удаление разных компонентов ---
        do_test("Add and remove different components", [&]() {
            size_t hashA = sharedComponentManager.addSharedComponent<TestSharedComponent>("A");
            size_t hashB = sharedComponentManager.addSharedComponent<TestSharedComponent>("B");

            assert(sharedComponentManager.getSharedComponent(hashA) != nullptr);
            assert(sharedComponentManager.getSharedComponent(hashB) != nullptr);

            sharedComponentManager.removeSharedComponent(hashA);
            sharedComponentManager.removeSharedComponent(hashB);

            assert(sharedComponentManager.getSharedComponent(hashA) == nullptr);
            assert(sharedComponentManager.getSharedComponent(hashB) == nullptr);
        });

        std::cout << "\nAll tests passed successfully!" << std::endl;

        return 0;
    }
}
//CONSTRUCTOR_ARGS(Test_ExcludeComponents::ExcludeTestSystem);