#pragma once

#include <entt/entt.hpp>
#include <iostream>
#include <unordered_map>
#include <functional>
#include <any> // Используем std::any для универсального хранения

#include "Callback.hpp"
#include "ComponentMetadata.hpp"
#include "ComponentSubscriberRegistry.hpp"
#include "DispatcherFunction.hpp"
#include "Debug/Debug.hpp"

// The type of the dispatcher function, which can handle any callback type.
// It takes a pointer to the callback object.
using Map = std::unordered_map<entt::id_type, DispatcherFunction>;
// using Array = std::vector<entt::id_type>;


class DispatcherMap {
public:

    // static Array& get();
    static Map& get2();
};

// template<typename T, typename TCallback>
// void registerDispatcher() {
//     std::cout << "-1 RunComponentRegistrationHandlerDeferredSubscriptions: DispatcherMap::get().size() = " << DispatcherMap::get2().size() << std::endl;
//
//     DispatcherMap::get2().emplace(
//         entt::type_id<T>().hash(),
//         [](void* callback_ptr) {
//             TCallback& callback = *static_cast<TCallback*>(callback_ptr);
//             callback.template operator()<T>();
//         }
//     );
//
// }

// template<typename TCallback>
// void registerDispatcher(entt::id_type type_id) {
//     DispatcherMap::get2().emplace(
//         type_id,
//         [](entt::meta_type type) {
//             TCallback callback;
//             callback(type);
//         }
//     );
// }

template<typename T, typename TCallback>
void registerDispatcher() {
    DispatcherMap::get2().emplace(
        entt::type_id<T>().hash(),
        // Эта лямбда-функция получает указатель на коллбэк,
        // который будет передан в callTemplatedFunction.
        [](std::any& callback_instance) {
            auto& callback = std::any_cast<Callback&>(callback_instance);
            callback.template operator()<T>();
            // TCallback& callback = *static_cast<TCallback*>(callback_ptr);
            // // Она вызывает шаблонный оператор на этом коллбэке,
            // // передавая ему тип T.
            // callback.template operator()<T>();
        }
    );
}

// template<typename T>
// void registerDeferredComponent() {
//     DispatcherMap::get().push_back(entt::type_id<T>().hash());
//     std::cout << "-1 RunComponentRegistrationHandlerDeferredSubscriptions: DispatcherMap::get().size() = " << DispatcherMap::get().size() << std::endl;
//
// }


// template<typename TCallback>
// void callTemplatedFunction(entt::meta_type type, TCallback callback) {
//     auto it = DispatcherMap::get().find(type.id());
//     if (it != DispatcherMap::get().end()) {
//         // Pass a pointer to the callback object
//         it->second(&callback);
//     }
// }

template<typename... ComponentTypes>
void callTemplatedFunction2(entt::id_type type_id, auto&& callback) {
    ((
        entt::type_id<ComponentTypes>().hash() == type_id
            ? (callback(entt::type_list<ComponentTypes>{}), void())
            : void()
    ), ...);
}


// template<typename TCallback>
// void callTemplatedFunction(entt::id_type type_id, TCallback& callback) {
//     auto it = DispatcherMap::get2().find(type_id);
//     if (it != DispatcherMap::get2().end()) {
//         // Pass a pointer to the callback object
//         it->second(&callback);
//     }
// }

// Correctly invoke the callback by passing a meta_type
// template<typename TCallback>
// void callTemplatedFunction(entt::id_type type_id, TCallback callback) {
//     // auto meta_type = entt::resolve(type_id);//TODO: не нужное условие, или нужное?
//     // if (meta_type) {
//         // callback(meta_type);
//         // return;
//         auto it = DispatcherMap::get2().find(type_id);
//         std::cout << "1 callTemplatedFunction" << ComponentSubscriberRegistry::getCallbacks().size() << std::endl;
//
//         if (it != DispatcherMap::get2().end()) {
//         std::cout << "2 callTemplatedFunction" << ComponentSubscriberRegistry::getCallbacks().size() << std::endl;
//
//             it->second(&callback);
//             // it->second(meta_type); // Call the stored dispatcher
//         std::cout << "3 callTemplatedFunction" << ComponentSubscriberRegistry::getCallbacks().size() << std::endl;
//
//         }
//     // }
// }

// 2. callTemplatedFunction теперь также универсальна
template<typename TCallback>
void callTemplatedFunction(entt::id_type type_id, TCallback& callback) {
    DEBUG::Log("А НУ ЧО 4?");

    auto it = DispatcherMap::get2().find(type_id);
    // DEBUG::Log("А НУ ЧО 5?");
    // entt::meta::visit([]<typename T>() {
    //     if (auto type = entt::resolve<T>(); type.func("init")) {
    //         type.func("init").invoke({});
    //     }
    // });

    DEBUG::Log("А НУ ЧО 6?");
    if (it != DispatcherMap::get2().end()) {

        // Упаковываем наш колбэк в std::any
    DEBUG::Log("А НУ ЧО 7?");
        std::any any_callback = std::ref(callback);
    DEBUG::Log("А НУ ЧО 8?");

        it->second(any_callback);
    DEBUG::Log("А НУ ЧО 9?");

    }
}

struct Callback4 : public Callback {
    template<typename T>
    void operator()() const {
        std::cout << "zgzg 55 Callback: Registered component: " << typeid(T).name() << std::endl;
    }
};

static void RunComponentRegistrationHandlerDeferredSubscriptions() {
    std::cout << "1 RunComponentRegistrationHandlerDeferredSubscriptions: DispatcherMap::get().size() = " << DispatcherMap::get2().size() << std::endl;
    std::cout << "-3 [LOLCHECK]: DispatcherMap()::get().size() " << DispatcherMap::get2().size() << std::endl;
    std::cout << "-2 [LOLCHECK]: getCallbacks().size() " << ComponentSubscriberRegistry::getCallbacks().size() << std::endl;

    for (const auto& it : DispatcherMap::get2()) {
        std::cout << "3 sdasda222 2 QQWE EE  in JSBridge Registered component: " << std::endl;
        std::cout << "-1 [LOLCHECK]: getCallbacks().size() " << ComponentSubscriberRegistry::getCallbacks().size() << std::endl;

        for (const auto& func : ComponentSubscriberRegistry::getCallbacks()) {
            entt::id_type type_id = it.first;
        std::cout << "555 sdasda222 2 QQWE EE  in JSBridge Registered component: " << std::endl;
            func(type_id);
            // Callback4 callback4;
            // it.second(&&func);
            // func(type_id);
        }
    }
}