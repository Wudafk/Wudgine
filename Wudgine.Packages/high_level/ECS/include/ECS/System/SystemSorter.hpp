#pragma once

#include <vector>
#include <unordered_map>
#include <typeindex>
#include <memory>
#include <tuple>
#include <stdexcept>

#include <typeindex>
#include <functional>

#include "ECS/System/iSystem.hpp"
#include "SystemDependencyTraits.hpp"
#include "Debug/Debug.hpp"
#include "Debug/DebugMacros.hpp"

namespace ECS {

    // Вспомогательная структура для сортировки
    struct SortableSystemInfo {
        std::type_index systemType;
        std::type_index groupType;
        double frequency;
        std::function<void(const std::function<void(std::type_index, DependencyType)>&)> forEachDependency;
        bool isGroup; // ✅ ИСПРАВЛЕНИЕ: Новый флаг для определения, является ли система группой
    };

    class SystemSorter {
    public:
        // Теперь метод Sort принимает unordered_map со структурами SortableSystemInfo
        std::vector<std::type_index> Sort(
                const std::unordered_map<std::type_index, SortableSystemInfo>& systemsInfo) {

            std::unordered_map<std::type_index, std::vector<std::type_index>> adjacencyList;
            std::unordered_map<std::type_index, size_t> inDegree;
            std::vector<std::type_index> sortedSystems;

            // 1. Создаём граф зависимостей
            for (const auto& pair : systemsInfo) {
                const auto& typeId = pair.first;
                inDegree[typeId] = 0;
            }

            for (const auto& pair : systemsInfo) {
                const auto& typeId = pair.first;
                const auto& info = pair.second;

                // Используем сохраненный лямбда-метод для итерации по зависимостям
                info.forEachDependency(
                        [&](std::type_index dependencyTypeId, DependencyType depType) {
                            if (systemsInfo.count(dependencyTypeId)) {
                                if (depType == DependencyType::UpdateBefore) {
                                    adjacencyList[typeId].push_back(dependencyTypeId);
                                    inDegree[dependencyTypeId]++;
                                } else if (depType == DependencyType::UpdateAfter) {
                                    adjacencyList[dependencyTypeId].push_back(typeId);
                                    inDegree[typeId]++;
                                }
                            }
                        });
            }

            // 2. Выполняем топологическую сортировку (алгоритм Кана)
            std::vector<std::type_index> queue;
            for (const auto& pair : inDegree) {
                if (pair.second == 0) {
                    queue.push_back(pair.first);
                }
            }

            while (!queue.empty()) {
                std::type_index currentSystemId = queue.back();
                queue.pop_back();
                sortedSystems.push_back(currentSystemId);

                if (adjacencyList.count(currentSystemId)) {
                    for (const auto& dependentSystemId : adjacencyList.at(currentSystemId)) {
                        inDegree[dependentSystemId]--;
                        if (inDegree[dependentSystemId] == 0) {
                            queue.push_back(dependentSystemId);
                        }
                    }
                }
            }

            // Проверка на циклические зависимости
            if (sortedSystems.size() != systemsInfo.size()) {
                DEBUG::Throw("Обнаружены циклические зависимости в системах.");
                return sortedSystems;
            }

            return sortedSystems;
        }
    };
}