#pragma once

#include <memory>
#include <vector>
#include <typeindex>
#include <unordered_map>

#include "entt/entt.hpp"
#include "ECS/api/iReactiveSystem.hpp"
#include "Entity/EntityManager.hpp"

namespace ECS {

    class ReactiveSystemManager {
        std::shared_ptr<Wu::DI::DIContainer> _container;
        EntityManager &_entityManager;
    public:
        ReactiveSystemManager(std::shared_ptr<Wu::DI::DIContainer> p_container, EntityManager &p_entityManager) : _container(p_container), _entityManager(p_entityManager) {}

        template<typename TSystem, typename... Args>
        std::shared_ptr<TSystem> addSystem(Args&&... args) {

            // Проверяем, существует ли система данного типа
            if (_systems.find(typeid(TSystem)) != _systems.end()) {
                // Если да, выбрасываем исключение или возвращаем ошибку
                // Это предотвращает добавление двух одинаковых систем
                return nullptr;
            }

//            auto system = std::make_shared<System>(std::forward<Args>(args)...);
            auto systemPtr = _container->template ResolveAndConstruct<TSystem>(args...);
//
            systemPtr->subscribe(*_entityManager.getRegistry());
            _systems[typeid(TSystem)] = systemPtr;
            return systemPtr;
        }

    private:
        // Используем map для быстрого поиска и предотвращения дубликатов
        std::unordered_map<std::type_index, std::shared_ptr<iBaseReactiveSystem>> _systems;
    };
}