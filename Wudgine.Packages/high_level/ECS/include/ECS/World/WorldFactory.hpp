#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <functional> // Для std::function
#include <iostream>
#include <stdexcept>
// #src "ECS/api/IComponentSerializer.hpp" // <--- УДАЛЯЕМ эту строку
// #include "World.hpp"
// #include "ECS/api/iBaseSystem.hpp" // Этот интерфейс остается, так как системы - это базовая логика мира

namespace ECS {
    // class World;
    // class iBaseSystem; // Forward declaration

    // Структура для конфигурации компонента
    struct ComponentConfig {
        std::string name;
    };

    // Структура для конфигурации системы
    struct SystemConfig {
        std::string name;
    };

    // Структура для конфигурации мира
    struct WorldConfiguration {
        std::string name;
        //std::vector<ComponentConfig> components_to_register; // Можно оставить для мета-информации
        std::vector<SystemConfig> systems;
        // ... другие настройки мира ...

        std::string print() const {
            return "name: " + name + " systems[" + systems[0].name + "," + systems[1].name + "]";
        };
    };


    class WorldFactory {
    public:
        WorldFactory();

        // Методы для регистрации функций-создателей СИСТЕМ (остаются)
        // void registerSystemCreator(const std::string &name, std::function<iBaseSystem*()> creator_func);

        WorldConfiguration loadWorldConfiguration(const std::string &configName) const;

    protected:
        // Эти методы теперь используют зарегистрированные функции-создатели
        // registerSerializers() УДАЛЯЕМ или переименовываем, если оно для чего-то другого.
        // Если "components_to_register" используются просто для того, чтобы сказать ECS
        // о том, какие компоненты будут использоваться в мире (без сериализации),
        // то CoreECSWorld должен иметь метод для "регистрации типа компонента".
        // virtual void LoadSystems(Core::World *world, const std::vector<SystemConfig> &systemConfigs);

        // Добавляем заглушку для регистрации типов компонентов, если это нужно CoreECSWorld
        // (без привязки к сериализаторам)
        // void registerComponentTypes(Core::World *world, const std::vector<ComponentConfig> &componentConfigs);
    private:
        std::map<std::string, WorldConfiguration> mockWorldConfigurations; // Пример конфигураций

        // Карта функций-создателей СИСТЕМ (остается)
        // std::map<std::string, std::function<iBaseSystem*()> > systemCreators;

        // componentSerializerCreators УДАЛЯЕМ
        // std::map<std::string, std::function<std::unique_ptr<IComponentSerializer>()>> componentSerializerCreators;
    };

    // template<typename Derived>
    // class iRegisterableSystem;

    // // Определение концепта
    // template<typename T>
    // concept IsCoreSystemWithWorldFactory = std::is_base_of_v<Core::iRegisterableSystem<T>, T> && requires
    // {
    //     // Проверяем, что у T есть статический метод RegisterCreation()
    //     // с подходящей сигнатурой (здесь void(), но можно уточнить)
    //     // { T::RegisterCreation(std::declval<Core::World&>()) } -> std::same_as<Core::iBaseSystem*>;
    //     // { T::RegisterCreation(std::declval<Core::WorldFactory &>()) } -> std::same_as<void>;
    // };

    // template<typename T>
    // concept IsCoreSystem = std::is_base_of_v<Core::iSystem<T>, T>;

    // template<Core::IsCoreSystemWithWorldFactory T>
    // static void RegisterSystemCreation(Core::WorldFactory &factory, Core::World& world) {
    //     // factory.registerSystemCreator("MovementSystem", [&world]() -> Core::iBaseSystem* {
    //     //     return T::RegisterCreation(world);
    //     // });
    // }
} // namespace ECS
