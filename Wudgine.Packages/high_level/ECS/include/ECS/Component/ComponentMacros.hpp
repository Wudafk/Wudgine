#pragma once

#include "ComponentSubscriberRegistry.hpp"
#include "ComponentDispatcher.hpp"
#include <entt/entt.hpp>

#define MAKE_UNIQUE_NAME_HELPER(name, counter) name ## counter
#define MAKE_UNIQUE_NAME(name, counter) MAKE_UNIQUE_NAME_HELPER(name, counter)
#define UNIQUE_VAR_NAME(base_name) MAKE_UNIQUE_NAME(base_name, __COUNTER__)

#define CONCAT_IMPL(a, b) a ## b
#define CONCAT(a, b) CONCAT_IMPL(a, b)

// Generates a unique name using __COUNTER__
#define UNIQUE_NAME(prefix) CONCAT(prefix, __COUNTER__)

#define SUBSCRIBE_TO_COMPONENT_REGISTRATION_INTERNAL(name, name2, callback) \
struct name2 { \
static void name() { \
std::cout << "w -1 LAST NO??" << std::endl; \
ComponentSubscriberRegistry::subscribe2([=](entt::id_type type_id) { \
std::cout<<"LAST NO?? type_id = "<<type_id<<std::endl; \
if (type_id) { \
std::cout<<"222 LAST NO?? type_id = "<<type_id<<std::endl; \
callTemplatedFunction(type_id, callback); \
} \
}); \
}; \
name2() { \
name(); \
} \
} name2 ## _instance;

// QWE::get_deferred_subscriptions().push_back(&name); \


// #define SUBSCRIBE_TO_COMPONENT_REGISTRATION_INTERNAL(name, callback) \
// static struct name { \
// name() { \
// ComponentSubscriberRegistry::subscribe([=](entt::meta_type type) { \
// if (type) { \
// callTemplatedFunction(type, callback); \
// } \
// }); \
// } \
// } UNIQUE_VAR_NAME(_subscriber_);

#define SUBSCRIBE_TO_COMPONENT_REGISTRATION_HELPER(name, name2, ...) SUBSCRIBE_TO_COMPONENT_REGISTRATION_INTERNAL(name, name2, __VA_ARGS__)

#define SUBSCRIBE_TO_COMPONENT_REGISTRATION(callback) \
SUBSCRIBE_TO_COMPONENT_REGISTRATION_HELPER(UNIQUE_NAME(Subscriber), UNIQUE_NAME(registration_linker), callback);
