//#include <entt/entt.hpp>

#include "../../include/ECS/System/SystemManager.hpp"
#include "../../include/ECS/System/SystemState.hpp"
#include "../../include/ECS/World/World.hpp"
#include "ECS/groups.hpp"
#include "ECS/systems/LinkedEntityGroupDestroySystem.hpp"
#include "Utils/EntityUtils.hpp"

using namespace ECS;

//Core::World *_world;
//EntityCommandBufferSystem *_entityCommandBufferSystem;

SystemManager::SystemManager(std::shared_ptr<Wu::DI::DIContainer> container) : _container(container) {

//SystemManager::SystemManager(Wu::DI::DIContainer &container) : _container(container), _entityCommandBufferSystem(this->RegisterSystem<EntityCommandBufferSystem>()) {
//    auto world_ptr = std::dynamic_pointer_cast<Core::World>(container.get<Core::World>());
//    _world = world_ptr.get();
//    Entity qwe;
//    _entityCommandBufferSystem->getCommandBuffer().destroyEntity(qwe);
//    RegisterSystem<InitializationSystemGroup>()
    PrimaryGroups::RegisterGroups(*this);
}


void SystemManager::Update(entt::registry& registry, double deltaTime, const ECS::SystemState& ss) {
    _w();
        // DEBUG::Log("[CHECK]: SystemManager::Update");

    if (_rootGroup) {
        _rootGroup->Update(registry, deltaTime, ss);
    } else {
        DEBUG::Error("SystemManager: Root group is not initialized!");
    }
}


// Метод, который возвращает вектор групп
const std::vector<std::shared_ptr<iBaseSystemGroup>> &SystemManager::GetSystemGroups() const {
    return _systemGroups;
}

//template<typename T>
//T* getRaw() const {
//    auto sharedPtr = get<T>();
//    auto rawPtr = std::dynamic_pointer_cast<T>(sharedPtr);
//    return rawPtr.get();
//}


//template<typename TSystem>
//TSystem &SystemManager::getSystem() {
//    auto typeId = std::type_index(typeid(TSystem));
//    auto it = _registeredSystems.find(typeId);
//
//    if (it == _registeredSystems.end() || !it->second) {
//        throw std::runtime_error("System not found or not initialized.");
//    }
//
//    // Explicitly cast the shared pointer to the derived type
//    auto derivedPtr = std::dynamic_pointer_cast<TSystem>(it->second);
//    if (!derivedPtr) {
//        throw std::runtime_error("Failed to cast system to the requested type.");
//    }
//
//    // Return the dereferenced pointer as a reference
//    return *derivedPtr;
//}

template<typename T>
std::shared_ptr<T> SystemManager::getSystemInfo(std::type_index typeId) {
    if (_registeredSystems.count(typeId)) {
        return std::static_pointer_cast<T>(_registeredSystems.at(typeId));
    }
    return nullptr;
}

std::type_index SystemManager::getGroupType(std::type_index typeId) {
    // Здесь должна быть логика, которая получает информацию о группе
    // из SystemDependencyTraits.
    // Это можно сделать, передав SystemInfo в трейт или используя
    // статическое отображение в SystemManager
    // ...
}

const std::shared_ptr<iBaseSystemGroup>& SystemManager::getRootGroup() const {
    return _rootGroup;
}

//std::string SystemManager::demangle(const char* name) {
//    int status = -1;
//    char* demangled = abi::__cxa_demangle(name, nullptr, nullptr, &status);
//    std::string result(status == 0 ? demangled : name);
//    if (demangled) {
//        free(demangled);
//    }
//    return result;
//}


// Вспомогательный метод для поиска группы по типу
std::shared_ptr<iBaseSystemGroup> SystemManager::findGroup(const std::type_index& groupType) const {
    for (const auto& group : _systemGroups) {
        if (group->GetType() == groupType) {
            return group;
        }
        // Возможно, потребуется рекурсивный поиск в дочерних группах
    }
    return nullptr;
}

// Реализация публичного метода для рантайма


// Вспомогательная рекурсивная функция для заполнения групп
// void SystemManager::populateGroup(
//         std::shared_ptr<SystemGroupNew> group,
//         const std::unordered_map<std::type_index, std::shared_ptr<SystemGroupNew>> &allGroups,
//         const std::unordered_map<std::type_index, std::unordered_map<std::type_index, SortableSystemInfo>> &childrenByParentGroup,
//         const std::unordered_map<std::type_index, ReturnType> &systemWrappers) {
//
//     if (!childrenByParentGroup.count(group->GetType())) {
//         return; // Эта группа не содержит дочерних элементов.
//     }
//
//     const auto& childrenInfo = childrenByParentGroup.at(group->GetType());
//     SystemSorter sorter;
//     std::vector<std::type_index> sortedChildren = sorter.Sort(childrenInfo);
//
//     for (const auto& typeId : sortedChildren) {
//         if (allGroups.count(typeId)) {
//             auto childGroup = allGroups.at(typeId);
//             group->AddChildGroup(childGroup);
//             populateGroup(childGroup, allGroups, childrenByParentGroup, systemWrappers);
//         } else if (systemWrappers.count(typeId)) {
//             SystemMetadata systemMetadata(typeId);
//             systemMetadata.name = EntityUtils::demangle(typeId.name());
//             iBaseSystem* systemInstance = _registeredSystems.at(typeId).get();
//             group->AddSystemDelegate(systemWrappers.at(typeId), systemInstance, systemMetadata);
//         } else {
//             DEBUG::Error("Обертка системы не найдена для типа: " + std::string(EntityUtils::demangle(typeId.name())));
//         }
//     }
//
//
// }

void SystemManager::SetupGroups() {
    // Шаг 1: Собираем информацию о всех группах и системах
    std::unordered_map<std::type_index, std::shared_ptr<iBaseSystemGroup>> groupInstances;
    for (const auto& systemInfoPair : _systemInfos) {
        if (systemInfoPair.second.isGroup) {
            auto groupInstance = std::static_pointer_cast<iBaseSystemGroup>(_registeredSystems.at(systemInfoPair.first));
            groupInstances.emplace(systemInfoPair.first, groupInstance);
        }
    }
    DEBUG::Log("groupInstances.len = " + std::to_string(groupInstances.size()));

    std::unordered_map<std::type_index, std::unordered_map<std::type_index, SortableSystemInfo>> childrenByParentGroup;

    for (const auto& systemInfoPair : _systemInfos) {
        childrenByParentGroup[systemInfoPair.second.groupType].emplace(systemInfoPair.first, systemInfoPair.second);
    }

    // Шаг 2: Создаем или очищаем корневую группу
    if (!_rootGroup) {
        _rootGroup = std::make_shared<iBaseSystemGroup>(std::type_index(typeid(void)), "Root Group");
        _systemGroups.clear();
        _systemGroups.push_back(_rootGroup);
    } else {
        _rootGroup->Clear(); // Очищаем, если уже существует
    }

    // Шаг 3: Запускаем рекурсивную сортировку
    _rootGroup->Sort(_systemInfos, childrenByParentGroup, _systemWrappersNew, groupInstances, _registeredSystems);
}

//void SystemManager::SetupGroups() {
//    // ✅ ИСПРАВЛЕНИЕ: Теперь мы используем новый флаг isGroup для фильтрации
//    std::unordered_map<std::type_index, std::shared_ptr<SystemGroup>> groupInstances;
//    for (const auto& systemInfoPair : _systemInfos) {
//        if (systemInfoPair.second.isGroup) {
//            auto groupInstance = std::static_pointer_cast<SystemGroup>(_registeredSystems.at(systemInfoPair.first));
//            groupInstances.emplace(systemInfoPair.first, groupInstance);
//        }
//    }
//
//    std::unordered_map<std::type_index, std::unordered_map<std::type_index, SortableSystemInfo>> childrenByParentGroup;
//    for (const auto& systemInfoPair : _systemInfos) {
//        childrenByParentGroup[systemInfoPair.second.groupType].emplace(systemInfoPair.first, systemInfoPair.second);
//    }
//
//    _rootGroup = std::make_shared<SystemGroup>(std::type_index(typeid(void)), "Root Group");
//    _systemGroups.clear();
//    _systemGroups.push_back(_rootGroup);
//
//    auto& rootNodesInfo = childrenByParentGroup[std::type_index(typeid(void))];
//    SystemSorter sorter;
//    std::vector<std::type_index> sortedRootNodes = sorter.Sort(rootNodesInfo);
//
//    for (const auto& typeId : sortedRootNodes) {
//        if (groupInstances.count(typeId)) {
//            _rootGroup->AddChildGroup(groupInstances.at(typeId));
//            populateGroup(groupInstances.at(typeId), groupInstances, childrenByParentGroup, _systemWrappers);
//        } else if (_systemWrappers.count(typeId)) {
//            AddSystemToHierarchy(_registeredSystems.at(typeId));
////            SystemMetadata systemMetadata(typeId);
////            systemMetadata.name = demangle(typeId.name());
////            Core::iSystem* systemInstance = _registeredSystems.at(typeId).get();
////            _rootGroup->AddSystemDelegate(_systemWrappers.at(typeId), systemInstance, systemMetadata);
//        } else {
//            DEBUG::Error("Обертка системы не найдена для типа: " + std::string(demangle(typeId.name())));
//        }
//    }
//}