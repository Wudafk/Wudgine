#pragma once

#include <entt/entt.hpp>
#include <functional>
#include <iostream>
#include <vector>

#include "DispatcherFunction.hpp"

using Callback1 = std::function<void(entt::id_type &)>;
using Callback2 = std::function<void(entt::meta_type &)>;

struct iComponentTypeTag {
    virtual std::any GetT();
};

template<typename T>
class ComponentTypeTag : public iComponentTypeTag {
    using type = T;

    std::any GetT() override { return type{}; };
};

class ComponentSubscriberRegistry {
public:
    static void subscribe2(void *callback) {
        getCallbacks2().push_back(callback);
        std::cout << "[LOLCHECK]: getCallbacks().size() " << getCallbacks().size() << std::endl;
    }

    static std::vector<void *> &getCallbacks2() {
        static std::vector<void *> callbacks;
        return callbacks;
    }

    static void subscribe(Callback1 callback) {
        getCallbacks().push_back(callback);
        std::cout << "[LOLCHECK]: getCallbacks().size() " << getCallbacks().size() << std::endl;
    }

    static std::vector<Callback1> &getCallbacks() {
        static std::vector<Callback1> callbacks;
        return callbacks;
    }

    template<typename T>
    static void notify() {
        // entt::meta_type meta_type = entt::resolve<T>();
        // if (!meta_type) return;
        // for (const auto& func : getCallbacks()) {
        //     func(meta_type);
        // }
    }
};
