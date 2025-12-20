#pragma once

#include "ReturnType.hpp"
#include "ECS/System/iSystem.hpp"
#include "ECS/System/SystemMetadata.hpp"
#include "ECS/System/SystemSorter.hpp"

using namespace ECS;

namespace ECS {
    class iBaseSystemGroup : public iBaseSystem {
    private:
        std::vector<ReturnType> _updateDelegatesNew;
        std::vector<std::shared_ptr<iBaseSystemGroup> > _childGroups;
        std::string _name;
        std::type_index _groupType;

        // Новый параллельный вектор для хранения метаданных систем
        std::vector<SystemMetadata> _systemMetadata;
        std::vector<SystemMetadata> _systemGroupMetadata;
        // Новый параллельный вектор для хранения указателей на системы
        std::vector<std::shared_ptr<iBaseSystem> > _systemInstancesNew;

    public:

        std::string getName() override {
            return _name;
        };

        void Sort(const std::unordered_map<std::type_index, SortableSystemInfo> &allSystemInfos,
                  const std::unordered_map<std::type_index, std::unordered_map<std::type_index, SortableSystemInfo> > &
                  childrenByParentGroup,
                  const std::unordered_map<std::type_index, ReturnType> &systemWrappersNew,
                  const std::unordered_map<std::type_index, std::shared_ptr<iBaseSystemGroup> > &groupInstances,
                  const std::unordered_map<std::type_index, std::shared_ptr<iBaseSystem> > &registeredSystems);

        explicit iBaseSystemGroup(const std::type_index &type, std::string name)
            : _name(std::move(name)), _groupType(type) {
        }

        explicit iBaseSystemGroup() : _name("Default Group"), _groupType(std::type_index(typeid(void))) {
        }

        void Clear() {
            _systemInstancesNew.clear();
            _updateDelegatesNew.clear();
            _childGroups.clear();
            _systemMetadata.clear();
        }


        void Update(entt::registry &registry, double deltaTime, const SystemState &p_systemState) {
            _w();

            //            // Создаем SystemState один раз для текущего кадра/группы
            //            ECS::SystemState systemState = {
            //                    .entityManager = p_systemState,
            //            };
            //            DEBUG::Log("Group Update: " + _name);
        // DEBUG::Log("[CHECK]: iBaseSystemGroup::Update");

            for (const auto &childGroup: _childGroups) {
                childGroup->Update(registry, deltaTime, p_systemState);
            }
            _w();

            // // Теперь используем параллельные векторы
            // for (size_t i = 0; i < _updateDelegates.size(); ++i) {
            //     if (_systemInstances[i]->isEnabled()) {
            //         //                    DEBUG::Log("System Update: " + _systemMetadata[i].name);
            //         _updateDelegates[i](registry, deltaTime, p_systemState);
            //     }
            // }
            _w();

            auto size = _updateDelegatesNew.size();
            for (size_t i = 0; i < size; ++i) {
        // DEBUG::Log("[CHECK]: iBaseSystemGroup::PreSystemUpdate 1");

                auto systemInstance = _systemInstancesNew[i];
                if (systemInstance->isEnabled()) {
        // DEBUG::Log("[CHECK]: iBaseSystemGroup::PreSystemUpdate 2 systemInstance.name = " + systemInstance->getName());
                    // std::cout << "systemInstance = " << systemInstance << std::endl;
                    auto delegate = _updateDelegatesNew[i];
        // DEBUG::Log("[CHECK]: iBaseSystemGroup::PreSystemUpdate 3");

                    delegate(systemInstance.get(), registry, deltaTime, p_systemState);
        // DEBUG::Log("[CHECK]: iBaseSystemGroup::DoneSystemUpdate 4");

                }
            }
        }

        void AddSystemDelegate(ReturnType delegate, const std::shared_ptr<iBaseSystem> &systemInstance,
                               SystemMetadata metadata) {
            if (!systemInstance) {
                DEBUG::Throw("Can't add an empty system");
            }
            _updateDelegatesNew.push_back(std::move(delegate));
            _systemInstancesNew.push_back(systemInstance);
            _systemMetadata.push_back(std::move(metadata));
        }

        void AddChildGroup(std::shared_ptr<iBaseSystemGroup> childGroup,
                               SystemMetadata metadata) {
            _childGroups.push_back(std::move(childGroup));
            _systemGroupMetadata.push_back(std::move(metadata));
        }

        std::type_index GetType() const {
            return _groupType;
        }

        // Обновленный рекурсивный метод, который возвращает строку
        std::string HierarchyToString(const std::string &indent = "", bool isLast = true) const {
            std::stringstream ss;
            ss << indent;
            ss << (isLast ? "└── " : "├── ");
            ss << "Group: " << _name << "\n";

            std::string newIndent = indent + (isLast ? "    " : "│   ");
            size_t totalChildren = _childGroups.size() + _systemMetadata.size();
            size_t count = 0;

            for (const auto &childGroup: _childGroups) {
                count++;
                ss << childGroup->HierarchyToString(newIndent, count == totalChildren);
            }

            for (const auto &metadata: _systemMetadata) {
                count++;
                ss << newIndent << (count == totalChildren ? "└── " : "├── ") << "System: " << metadata.name << "\n";
            }

            return ss.str();
        }
    };

}
