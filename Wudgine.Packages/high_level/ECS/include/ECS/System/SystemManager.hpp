#pragma once

#include <entt/entt.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <functional>
#include <tuple>
#include <type_traits>
#include <utility>
#include <typeindex>
#include <unordered_map>
#include <algorithm>
#include <stdexcept>

#include "ECS/SystemGroup/iBaseSystemGroup.hpp"
#include "ECS/SystemGroup/ReturnType.hpp"
#include "ECS/System/iSystem.hpp"
#include "SystemDependencyTraits.hpp"
#include "SystemUpdateMethodResolver.hpp"
#include "SystemSorter.hpp"
#include "DI/DIContainer.hpp"
#include "DI/ConstructorArgs.hpp"
#include "DI/DependencyResolver.hpp"
#include "Debug/Debug.hpp"
#include "Utils/EntityUtils.hpp"

namespace ECS {
    class SystemManager final {
    private:
        // Хранилище всех зарегистрированных систем (по типу)
        std::unordered_map<std::type_index, std::shared_ptr<iBaseSystem>> _registeredSystems;
        // Внутри SystemManager.hpp
        std::unordered_map<std::type_index, SortableSystemInfo> _systemInfos;
        // НОВОЕ: Хранилище готовых оберток для каждого типа системы
        // std::unordered_map<std::type_index, ReturnType> _systemWrappers;
        std::unordered_map<std::type_index, ReturnType> _systemWrappersNew;


        // Теперь мы храним вектор готовых групп
        std::vector<std::shared_ptr<iBaseSystemGroup>> _systemGroups;

        // Ссылка на DI-контейнер для разрешения зависимостей
        std::shared_ptr<Wu::DI::DIContainer> _container;

//        std::shared_ptr<EntityCommandBufferSystem> _entityCommandBufferSystem;

        std::shared_ptr<iBaseSystemGroup> _rootGroup;

        std::shared_ptr<iBaseSystemGroup> findGroup(const std::type_index& groupType) const;

    public:
        explicit SystemManager(std::shared_ptr<Wu::DI::DIContainer> container);

        void Update(entt::registry& registry, double deltaTime, const ECS::SystemState& ss);

        const std::shared_ptr<iBaseSystemGroup> &getRootGroup() const;

//        std::string demangle(const char *name);


        template<typename TSystem>
        void AddSystemToHierarchy(const std::shared_ptr<TSystem>& systemInstance) {
            auto typeId = std::type_index(typeid(TSystem));

            // Получаем информацию о группе из _systemInfos, которую заполнил RegisterSystem
            auto& systemInfo = _systemInfos.at(typeId);

            auto parentGroupId = systemInfo.groupType;

            // Находим родительскую группу в иерархии
            std::shared_ptr<iBaseSystemGroup> parentGroup = findGroup(parentGroupId);

            if (!parentGroup) {
                // Если родительская группа не найдена, это серьезная проблема
                // В продакшн-коде здесь должна быть обработка ошибки
                DEBUG::Throw("ERROR: Parent group not found for system " + std::string(EntityUtils::demangle(typeId.name())));
                return;
            }

            const int fps = TSystem::Frequency;
            const double TARGET_FPS = fps;
            const double FIXED_DELTA_TIME = 1.0 / TARGET_FPS;

            SystemMetadata systemMetadata(typeId, FIXED_DELTA_TIME);

            // Добавляем систему в найденную группу
            parentGroup->AddSystemDelegate(_systemWrappersNew.at(typeId), systemInstance, systemMetadata);

            // Опционально: можно локально пересортировать системы внутри группы
            // parentGroup->ResortSystems();
        }

        // Публичный метод для добавления системы в рантайме
        // template<typename TSystem>
        // std::shared_ptr<TSystem> AddSystem(std::shared_ptr<TSystem> systemPtr) {
        //     auto typeId = std::type_index(typeid(TSystem));
        //
        //     if (auto resolvedWrapper = SystemMethodResolver<TSystem>::ResolveAndCreateWrapper(systemPtr.get())) {
        //         // _systemWrappers.emplace(typeId, resolvedWrapper.value());
        //     } else {
        //         DEBUG::Throw("ERROR: System " + std::string(typeId.name()) + " has no valid 'Update' method.");
        //     }
        //
        //     // ✅ ИСПРАВЛЕНИЕ: Теперь мы всегда используем SystemDependencyTraits для определения родительской группы.
        //     // И устанавливаем флаг isGroup
        //     SortableSystemInfo sortableSystemInfo{
        //             typeId,
        //             SystemDependencyTraits<TSystem>::GetGroupType(),
        //             [](const std::function<void(std::type_index, DependencyType)> &callback) {
        //                 SystemDependencyTraits<TSystem>::ForEachDependency(callback);
        //             },
        //             std::is_base_of_v<iBaseSystemGroup, TSystem> && typeId != std::type_index(typeid(iBaseSystemGroup))
        //     };
        //
        //     // auto baseSystemPtr = static_pointer_cast<iBaseSystem>(systemPtr);
        //     _registeredSystems.emplace(typeId, systemPtr);
        //
        //     _systemInfos.emplace(typeId, sortableSystemInfo);
        //
        //     AddSystemToHierarchy(systemPtr);           // 2. Добавляем ее в иерархию
        //     return systemPtr;
        // }

        template<typename TSystem>
        std::shared_ptr<TSystem> &getSystem() {
            auto typeId = std::type_index(typeid(TSystem));
            auto it = _registeredSystems.find(typeId);

            if (it == _registeredSystems.end() || !it->second) {
                DEBUG::Throw("System not found or not initialized.");
                return nullptr;
            }

            // Explicitly cast the shared pointer to the derived type
            auto derivedPtr = std::dynamic_pointer_cast<TSystem>(it->second);
            if (!derivedPtr) {
                DEBUG::Throw("Failed to cast system to the requested type.");
                return nullptr;
            }

            return derivedPtr;

//            DEBUG::Log("AAHHAH");
//            // Return the dereferenced pointer as a reference
//            return *(derivedPtr.get());
        }

//        template<typename TSystem>
//        TSystem &getSystem() {
//            auto typeId = std::type_index(typeid(TSystem));
//            auto it = _registeredSystems.find(typeId);
//
//            if (it == _registeredSystems.end() || !it->second) {
//                throw std::runtime_error("System not found or not initialized.");
//            }
//
//            // Explicitly cast the shared pointer to the derived type
//            auto derivedPtr = std::dynamic_pointer_cast<TSystem>(it->second);
//            if (!derivedPtr) {
//                throw std::runtime_error("Failed to cast system to the requested type.");
//            }
//
//            DEBUG::Log("AAHHAH");
//            // Return the dereferenced pointer as a reference
//            return *(derivedPtr.get());
//        }

        template<typename T>
        std::shared_ptr<T> getSystemInfo(std::type_index typeId);

        std::type_index getGroupType(std::type_index typeId);



//        template<typename TSystem>
//        std::shared_ptr<TSystem> RegisterSystem2() {
//            auto typeId = std::type_index(typeid(TSystem));
//            if (_registeredSystems.count(typeId)) {
//                return nullptr;
//            }
//            // Убеждаемся, что система наследуется от iSystem (через iBaseSystem)
//            static_assert(std::is_base_of_v<Core::iSystem, TSystem>, "System must inherit from Core::iBaseSystem.");
//
//            // auto systemPtr = std::make_shared<TSystem>(std::forward<TArgs>(p_args)...);
//            std::shared_ptr<TSystem> systemPtr = _container.ResolveAndConstruct<TSystem>();
//            _registeredSystems[typeId] = systemPtr;
//            _systemInfos[typeId].systemType = typeId;
//
//            _systemInfos[typeId].forEachDependency = [](const std::function<void(std::type_index, DependencyType)>& callback) {
//                TSystem::GetDependencies(callback);
//            };
//
//            // Проверяем, является ли TSystem группой
//            if constexpr (std::is_base_of_v<Core::iBaseSystemGroup, TSystem>) {
//                // Если это группа, создаем ее как iBaseSystemGroup, но с типом TSystem
//                auto groupInstance = systemPtr;
//                // Также добавляем информацию о группе в _systemInfos
//                _systemInfos[typeId].groupType = std::type_index(typeid(void)); // Корневая группа
//            } else {
//                // Если это обычная система
//                _systemInfos[typeId].groupType = TSystem::GetGroupType();
//            }
//            return systemPtr;
//        }

// SystemManager.hpp


//         template<typename TSystem, typename... Args>
//         std::shared_ptr<TSystem> RegisterSystemOld(Args&&... p_args) {
//              static_assert("Wrong `Update` method signature");
//             // return nullptr;
//
//             auto typeId = std::type_index(typeid(TSystem));
//
//             if (_registeredSystems.count(typeId)) {
//                 DEBUG::Throw("ERROR: System already registered for type: " + std::string(typeId.name()));
//                 return std::static_pointer_cast<TSystem>(_registeredSystems[typeId]);
//             }
//
//             auto systemPtr = _container->ResolveAndConstruct<TSystem>(std::forward<Args>(p_args)...);
// //            auto qwe = std::static_pointer_cast<Core::iSystem>(systemPtr);
//
//             _registeredSystems.emplace(typeId, systemPtr);
//
//             // ИСПРАВЛЕНИЕ: Мы не создаем обертку для групп, так как они не обновляются как обычные системы
//             if constexpr (!std::is_base_of_v<iBaseSystemGroup, TSystem>) {
//                 if (auto resolvedWrapper = SystemMethodResolver<TSystem>::ResolveAndCreateWrapper(systemPtr.get())) {
//                     // _systemWrappers.emplace(typeId, resolvedWrapper.value());
//                 } else {
//                     DEBUG::Throw("ERROR: System " + std::string(typeId.name()) + " has no valid 'Update' method.");
//                 }
//             }
//
//             // ✅ ИСПРАВЛЕНИЕ: Теперь мы всегда используем SystemDependencyTraits для определения родительской группы.
//             // И устанавливаем флаг isGroup
//             SortableSystemInfo sortableSystemInfo{
//                     typeId,
//                     SystemDependencyTraits<TSystem>::GetGroupType(),
//                     [](const std::function<void(std::type_index, DependencyType)> &callback) {
//                         SystemDependencyTraits<TSystem>::ForEachDependency(callback);
//                     },
//                     std::is_base_of_v<iBaseSystemGroup, TSystem> && typeId != std::type_index(typeid(iBaseSystemGroup))
//             };
//
//             _systemInfos.emplace(typeId, sortableSystemInfo);
//
//             return systemPtr;
//         }


        template<typename TSystem, typename... Args>
        std::shared_ptr<TSystem> RegisterSystem(Args&&... p_args) {
            static_assert("Wrong `Update` method signature");

            auto typeId = std::type_index(typeid(TSystem));

            if (_registeredSystems.count(typeId)) {
                DEBUG::Throw("ERROR: System already registered for type: " + std::string(typeId.name()));
                return std::static_pointer_cast<TSystem>(_registeredSystems[typeId]);
            }

            auto systemPtr = _container->ResolveAndConstruct<TSystem>(std::forward<Args>(p_args)...);
//            auto qwe = std::static_pointer_cast<Core::iSystem>(systemPtr);

            _registeredSystems.emplace(typeId, systemPtr);

            // ИСПРАВЛЕНИЕ: Мы не создаем обертку для групп, так как они не обновляются как обычные системы
            if constexpr (!std::is_base_of_v<iBaseSystemGroup, TSystem>) {
                auto resolvedWrapper = SystemUpdateMethodResolver<TSystem>::ResolveAndCreateWrapper();
                // if (resolvedWrapper != nullptr) {
                    // _systemWrappers.emplace(typeId, resolvedWrapper.value());
                    _systemWrappersNew.emplace(typeId, resolvedWrapper);
                // } else {
                    // DEBUG::Throw("ERROR: System " + std::string(typeId.name()) + " has no valid 'Update' method.");
                // }
            }


            const int fps = TSystem::Frequency;
            const double TARGET_FPS = fps;
            const double FIXED_DELTA_TIME = 1.0 / TARGET_FPS;

            // ✅ ИСПРАВЛЕНИЕ: Теперь мы всегда используем SystemDependencyTraits для определения родительской группы.
            // И устанавливаем флаг isGroup
            SortableSystemInfo sortableSystemInfo{
                    typeId,
                    SystemDependencyTraits<TSystem>::GetGroupType(),
                    .frequency = FIXED_DELTA_TIME,
                    [](const std::function<void(std::type_index, DependencyType)> &callback) {
                        SystemDependencyTraits<TSystem>::ForEachDependency(callback);
                    },
                    std::is_base_of_v<iBaseSystemGroup, TSystem> && typeId != std::type_index(typeid(iBaseSystemGroup)),
            };

            _systemInfos.emplace(typeId, sortableSystemInfo);
            DEBUG::Log("Registered type: " + std::string(typeId.name()));

            return systemPtr;
        }


        void SetupGroups();

        const std::vector<std::shared_ptr<iBaseSystemGroup>> &GetSystemGroups() const;
    };
}
