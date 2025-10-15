
// #include "ECS/SystemGroupNew.hpp"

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
#include <tuple>
#include <type_traits>
#include <memory>
#include <utility>
#include <functional> // Для std::ref

#include "Utils/EntityUtils.hpp"

// using namespace ECS;


/*
void SystemGroupNew::Sort(const std::unordered_map<std::type_index, SortableSystemInfo>& allSystemInfos,
     const std::unordered_map<std::type_index, std::unordered_map<std::type_index, SortableSystemInfo>>& childrenByParentGroup,
     const std::unordered_map<std::type_index, ReturnTypeNew>& systemWrappersNew,
     const std::unordered_map<std::type_index, std::shared_ptr<SystemGroupNew>>& groupInstances,
     const std::unordered_map<std::type_index, std::shared_ptr<iBaseSystem>>& registeredSystems) {

    // 1. Очищаем текущие делегаты и дочерние группы
    _updateDelegates.clear();
    _systemInstances.clear();
    _systemMetadata.clear();
    _childGroups.clear();

    // 2. Получаем информацию о дочерних элементах этой группы
    if (childrenByParentGroup.count(this->GetType())) {
        auto& childrenInfo = childrenByParentGroup.at(this->GetType());

        // 3. Сортируем дочерние элементы
        SystemSorter sorter;
        std::vector<std::type_index> sortedChildren = sorter.Sort(childrenInfo);

        // 4. Добавляем элементы в отсортированном порядке
        for (const auto& typeId : sortedChildren) {
            if (groupInstances.count(typeId)) {
                // Это дочерняя группа, добавляем её и рекурсивно сортируем
                auto childGroup = groupInstances.at(typeId);
                this->AddChildGroup(childGroup);
                childGroup->Sort(allSystemInfos, childrenByParentGroup, systemWrappersNew, groupInstances, registeredSystems);
            } else if (systemWrappersNew.count(typeId)) {
                // Это система, добавляем её делегат
                SystemMetadata systemMetadata(typeId);

                systemMetadata.name = EntityUtils::demangle(typeId.name());

                iBaseSystem* systemInstance = registeredSystems.at(typeId).get();

                this->AddSystemDelegate(systemWrappersNew.at(typeId), systemInstance, systemMetadata);
            }
        }
    }
}
*/
