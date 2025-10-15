#pragma once

#include <string>
#include <vector>
#include <cstdint> // Для std::uint8_t
#include <memory>  // Для std::unique_ptr
#include <entt/entt.hpp> // Для entt::registry и Entity

namespace ECS {

// Базовый интерфейс для сериализаторов компонентов.
// Все конкретные сериализаторы (например, PositionComponentSerializer)
// должны наследовать от этого класса.
class iComponentSerializer {
public:
    // Виртуальный деструктор для корректного удаления через базовый указатель.
    virtual ~iComponentSerializer() = default;

    // Метод для получения имени компонента, который этот сериализатор обрабатывает.
    // Это имя должно совпадать с тем, что вы используете в WorldConfiguration.
    virtual const std::string& getComponentName() const = 0;

    // Метод для сериализации компонента из сущности в вектор байтов.
    // registry: Реестр ECS, из которого нужно получить компонент.
    // entity: Сущность, компонент которой нужно сериализовать.
    // Возвращает вектор байтов, представляющих сериализованные данные компонента.
    virtual std::vector<std::uint8_t> serialize(entt::registry& registry, Entity entity) const = 0;

    // Метод для десериализации компонента из вектора байтов в сущность.
    // registry: Реестр ECS, в который нужно добавить/обновить компонент.
    // entity: Сущность, для которой нужно десериализовать компонент.
    // data: Вектор байтов, содержащий сериализованные данные компонента.
    // Возвращает true, если десериализация прошла успешно, false в противном случае.
    virtual bool deserialize(entt::registry& registry, Entity entity, const std::vector<std::uint8_t>& data) = 0;

    // Метод для получения размера компонента в байтах.
    // Может быть полезен для предварительного выделения памяти или проверки.
    virtual size_t getComponentSize() const = 0;

    // Метод для регистрации самого компонента в реестре EnTT,
    // если это необходимо (например, для использования entt::registry::ctx() или других мета-функций).
    // Хотя обычно компоненты регистрируются автоматически при первом добавлении,
    // этот метод может быть полезен для пред-регистрации типов.
    // virtual void registerComponentType(entt::registry& registry) = 0; // Опционально, если вам это нужно
};

} // namespace ECS