#pragma once

#include "JSSystemMetadata.hpp"
#include "ECS/System/iSystem.hpp"
#include "ECS/System/SystemState.hpp"
#include "entt/entity/registry.hpp"
#include "entt/meta/resolve.hpp"

class JSSystem : public ECS::iBaseSystem {
private:
    JSSystemMetadata m_metadata; // Хранит распарсенный JSON

public:
    std::string getName() override {
        return m_metadata.name;
    }

    // Используется для заполнения m_metadata при регистрации из JS
    void setConfig(const JSSystemConfigParser& config) {
        m_metadata.config = config;
    }

    std::type_index ResolveTypeFromName(std::string name) const {
        //TODO:: надо по имени системы или группы найти тип системы или группы
        return typeid(void);
    }

    // ⭐ НОВЫЙ МЕТОД: Итератор по зависимостям на основе строк
    void ForEachDependency(const std::function<void(std::type_index, DependencyType)>& callback) const {

        // ⚠️ ПРЕДУПРЕЖДЕНИЕ: Нам нужен механизм преобразования 'имени' в 'std::type_index'.
        // Предполагаем, что у вас есть функция:
        // std::type_index ResolveTypeFromName(const std::string& name);

        // 1. UpdateInGroup
        if (!m_metadata.config.UpdateInGroup.empty()) {
            std::type_index groupType = ResolveTypeFromName(m_metadata.config.UpdateInGroup);
            if (groupType != typeid(void)) {
                // Здесь GroupType трактуется как зависимость UpdateInGroup
                callback(groupType, DependencyType::UpdateInGroup);
            }
        }

        // 2. UpdateBefore
        for (const auto& name : m_metadata.config.UpdateBefore) {
            std::type_index depType = ResolveTypeFromName(name);
            if (depType != typeid(void)) {
                callback(depType, DependencyType::UpdateBefore);
            }
        }

        // 3. UpdateAfter
        for (const auto& name : m_metadata.config.UpdateAfter) {
            std::type_index depType = ResolveTypeFromName(name);
            if (depType != typeid(void)) {
                callback(depType, DependencyType::UpdateAfter);
            }
        }
    }

    // ... остальные методы (Update, GetRequiredComponents, ...)

    // ВАЖНО: Вызов Update должен инициировать передачу данных
    void Update(entt::registry &registry, double deltaTime) {
        // 1. Вызываем GetContiguousBuffers, передавая m_requiredComponentNames
        // (Вам нужно адаптировать GetContiguousBuffers, чтобы он был доступен здесь)

        // 2. Создание остальных аргументов
        // Добавляем deltaTime
        JSValueRef deltaTime_js = JSValueMakeNumber(m_ctx, deltaTime);

        // Собираем финальный массив аргументов (deltaTime + компоненты)
        std::vector<JSValueRef> arguments;
        arguments.push_back(deltaTime_js);
        arguments.insert(arguments.end(), m_js_component_wrappers.begin(), m_js_component_wrappers.end());

        // 3. Вызов JS-функции
        // Предполагаем, что у вас есть член класса m_jsUpdateFunctionRef,
        // который хранит ссылку на JS-функцию (например, System.Update)

        callJSSystemUpdate(m_ctx, m_jsUpdateFunctionRef, arguments);
    }

    // ...
};

#include <Ultralight/Ultralight.h>
#include <JavaScriptCore/JSObjectRef.h>
#include <iostream>
#include <string>


void ECS::Scheduler::RegisterJSSystem(std::shared_ptr<JSSystem> jsWrapper) {
    // 1. Setup the dynamic metadata (JSSystemMetadata)
    auto metadata = jsWrapper->GetMetadata();

    // 2. TEMPORARILY set the static trait with the dynamic metadata (the hack)
    SystemDependencyTraits<ECS::JSSystemMarker>::Metadata = metadata;

    // 3. Call the generic RegisterSystem using the marker type
    // The TSystem passed here is the JSSystemMarker
    auto jsSystemPtr = this->RegisterSystem<ECS::JSSystemMarker>(/* Args if needed */);

    // Note: The HandleDynamicRegistration specialization cleans up the static metadata!
}


// (Вам понадобится реализация ConvertJSString)
