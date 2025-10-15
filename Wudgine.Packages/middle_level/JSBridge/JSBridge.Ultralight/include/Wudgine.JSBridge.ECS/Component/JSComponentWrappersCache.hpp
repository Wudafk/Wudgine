#pragma once

#include <functional>
#include <typeindex>
#include <unordered_map>
#include <Ultralight/Ultralight.h>
#include <memory>
#include <string>

#include "iJSComponent.hpp"

class JSComponentWrappersCache {
private:
    std::unordered_map<std::type_index, std::unique_ptr<iBaseJSComponent>> _cppWrappers;
    std::unordered_map<std::type_index, JSValueRef> _jsObjects;
    std::unordered_map<std::string, std::type_index> _jsTypeByName;

    // ⭐ ИСПРАВЛЕНИЕ: Лямбда должна возвращать std::unique_ptr<BaseJSComponentWrapper>
    // Здесь мы используем std::function, который будет создавать и возвращать указатель.
    using CreateWrapperFn = std::function<std::unique_ptr<iBaseJSComponent>(JSContextRef)>;
    std::unordered_map<std::type_index, CreateWrapperFn> _jsCreateWrapperMethodByType;

    using ClassDefFn = std::function<void(JSClassDefinition&)>;
    std::unordered_map<std::type_index, ClassDefFn> _jsClassDefMakers;

    std::unordered_map<std::type_index, JSClassRef> _jsClassRefs;

public:
    // ... (конструктор и т.д.) ...

    JSClassRef ensureClassRefExists(std::type_index type) {
        if (_jsClassRefs.count(type)) {
            return _jsClassRefs.at(type);
        }

        if (_jsClassDefMakers.count(type)) {
            // 1. Получаем определение класса
            JSClassDefinition def = kJSClassDefinitionEmpty;
            _jsClassDefMakers.at(type)(def);

            // 2. Создаем и сохраняем JSClassRef
            JSClassRef classRef = JSClassCreate(&def);
            _jsClassRefs[type] = classRef;
            return classRef;
        }

        return nullptr; // Класс не найден
    }

    JSObjectRef create_js_wrapper(JSContextRef ctx, iBaseJSComponent* wrapper_ptr) {
        // Определяем тип (через RTTI, typeid)
        std::type_index type = typeid(*wrapper_ptr);

        // 1. Получаем класс из кеша (будет создан один раз)
        JSClassRef classRef = this->ensureClassRefExists(type);

        // 2. Создаем и привязываем объект
        JSObjectRef js_object = JSObjectMake(ctx, classRef, nullptr);
        JSObjectSetPrivate(js_object, wrapper_ptr);

        return js_object;
    }

    JSValueRef getOrCreateWrapperByName(JSContextRef ctx, const std::string& name) {
        if (_jsTypeByName.count(name)) {
            auto jsType = _jsTypeByName.at(name);

            // 1. Возврат из кеша JS-объектов
            if (_jsObjects.count(jsType)) {
                return _jsObjects.at(jsType);
            }

            // 2. Создание, если нет в кеше
            if (_jsCreateWrapperMethodByType.count(jsType)) {
                auto& jsCreateWrapperMethod =  _jsCreateWrapperMethodByType.at(jsType);

                // 2a. Создание C++ обертки
                // Получаем unique_ptr<BaseJSComponentWrapper>
                std::unique_ptr<iBaseJSComponent> wrapper = jsCreateWrapperMethod(ctx);
                iBaseJSComponent* wrapper_ptr = wrapper.get(); // Получаем сырой указатель для привязки

                // Сохраняем unique_ptr в кеше
                _cppWrappers[jsType] = std::move(wrapper);

                // 2b. Создание JS объекта, привязанного к C++ обертке
                JSObjectRef js_obj = create_js_wrapper(ctx, wrapper_ptr);

                // Кешируем и возвращаем
                _jsObjects[jsType] = js_obj;
                return js_obj;
            }
            return JSValueMakeNull(ctx); // В случае ошибки
        }

        // Компонент не зарегистрирован по имени
        return JSValueMakeNull(ctx);
    }

    template<typename T>
    void RegisterCreateJSComponentWrapper() {
        // ⭐ ИСПРАВЛЕНИЕ: Корректная лямбда-функция для создания unique_ptr
        // _jsCreateWrapperMethodByType[typeid(T)] = [](JSContextRef ctx) -> std::unique_ptr<iBaseJSComponent> {
        //     // Здесь должна быть логика регистрации самого JS класса (JSClassDefinition)
        //     // Но сама обертка создается здесь:
        //     return std::make_unique<JSComponent<T>>();
        // };
        _jsCreateWrapperMethodByType[typeid(T)] = [](JSContextRef ctx) -> std::unique_ptr<iBaseJSComponent> {
            // NOTE: Мы не передаем здесь componentPtr, он будет установлен позже
            return std::make_unique<JSComponent<T>>(nullptr); // Передаем nullptr в конструктор
        };

        // ⭐ ДОБАВЛЕНИЕ: Регистрация имени в _jsTypeByName
        _jsTypeByName[T::id] = typeid(T);

        // 3. Вызываем функцию, которая создаст и сохранит JSClassRef (см. ниже)
        // this->ensureClassRefExists(typeid(T));

        JSClassDefinition def = kJSClassDefinitionEmpty;
        JSComponent<T>::template RegisterPositionWrapper(def);
        _jsClassDefMakers[typeid(T)] = JSClassCreate(&def);
    }

    // Метод для подмены указателя (вызывается в цикле ECS)
    void updateWrapperPointer(std::type_index type, void *ptr) {
        if (_cppWrappers.count(type)) {
            // Используем dynamic_cast для безопасного приведения, если нет уверенности в наследовании
            // Но статическое приведение здесь обычно достаточно, если иерархия правильна.
            auto* setter = static_cast<iJSComponentPointerSetter *>(_cppWrappers.at(type).get());
            if (setter) {
                 setter->setPointer(ptr);
            }
        }
        // Если обертка не существует, мы ничего не делаем, что логично.
    }
};
