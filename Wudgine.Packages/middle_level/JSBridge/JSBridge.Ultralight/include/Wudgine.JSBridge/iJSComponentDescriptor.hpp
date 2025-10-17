#pragma once

#include <Ultralight/Ultralight.h>
#include <AppCore/JSHelpers.h>
#include <entt/entt.hpp>
#include <typeindex>
#include <unordered_map>
#include "ECS/api/iComponent.hpp"
#include <AppCore/JSHelpers.h>
#include <JavaScriptCore/JSStringRef.h>
#include "Debug/Debug.hpp"
#include "ECS/Component/ComponentMetadata.hpp"
#include "ECS/Component/GlobalMetadataRegistry.hpp"
#include "ECS/meta/MetaPropertyNamesMap.hpp"
#include "Gameplay/components/ScreenPosition.hpp"


namespace Wudgine::JSBridge {
    using namespace ultralight;

    struct iJSComponentDescriptor {
        virtual std::string Name() const = 0;

        virtual JSValue CreateBuffer(JSContextRef ctx, entt::registry &registry) const = 0;

        virtual JSObject Metadata(JSContextRef ctx) const = 0;

        virtual ~iJSComponentDescriptor() = default;
    };

    inline std::vector<std::shared_ptr<Wudgine::JSBridge::iJSComponentDescriptor> > g_binders;
    inline std::map<std::string, std::shared_ptr<Wudgine::JSBridge::iJSComponentDescriptor> > g_bindersMap;

    // A simple struct that holds an instance of the Registrar
    template<typename T>
    struct GlobalRegistrar {
    public:
        GlobalRegistrar(std::string fullName) {
            Register<T>(fullName);
        }

    public:
        template<class TComponent>
        static void Register(std::string fullName) {
            DEBUG::Log("Register = fullName = " + fullName);
            auto componentDescriptor = std::make_shared<TComponent>();
            Wudgine::JSBridge::g_binders.emplace_back(componentDescriptor);
            Wudgine::JSBridge::g_bindersMap.emplace(fullName, componentDescriptor);
        }
    };
}


// Create a global instance of the registrar.
// Its constructor will be called automatically before main().

namespace Wudgine::JSBridge {
    using namespace ultralight;
    //
    //struct iJSComponentDescriptor {
    //    virtual std::string Name() const = 0;
    //
    //    virtual JSValue CreateBuffer(JSContextRef ctx, entt::registry &registry) const = 0;
    //
    //    virtual JSObject Metadata(JSContextRef ctx) const = 0;
    //
    //    virtual ~iJSComponentDescriptor() = default;
    //};
    //

    // Helper to get a string name for a given C++ type.
    // You need to implement this for all types you use.
    static std::string getJSDataTypeName(entt::type_info info) {
        if (info.name() == "float") {
            return "Float32";
        }
        if (info.name() == "double") {
            return "Float64";
        }
        auto str = std::string("Unknown type size for: ") + std::string(info.name().data());
        DEBUG::Throw(str);
        return "unknown";
    }

    // #define REGISTER_JS_COMPONENT(ComponentType, ComponentNameStr)                                                                            \
    //     struct ComponentType##Binder : Wudgine::JSBridge::iJSComponentDescriptor {                                                                 \
    //         std::string Name() const override { return ComponentNameStr; }                                                                    \
    //                                                                                                                                               \
    //         JSValue CreateBuffer(JSContextRef ctx, entt::registry& registry) const override {                                                 \
    //             void* ptr = registry.storage<ComponentType>().raw();                                                                          \
    //             size_t size = registry.storage<ComponentType>().size() * sizeof(ComponentType);                                               \
    //             return JSObjectMakeArrayBufferWithBytesNoCopy(ctx, ptr, size, nullptr, nullptr, nullptr);                                     \
    //         }                                                                                                                                     \
    //                                                                                                                                               \
    //         JSObject Metadata() const override {                                                                                              \
    //             JSObject meta;                                                                                                                \
    //             auto type = entt::resolve<ComponentType>();                                                                                   \
    //             if (type) {                                                                                                                   \
    //                 meta["size"] = JSValue((uint32_t)type.sizeof_());                                                                         \
    //                 JSArray fields;                                                                                                           \
    //                 for (auto data : type.data()) {                                                                                           \
    //                     JSObject field;                                                                                                       \
    //                     field["type"] = JSValue(getJSDataTypeName(data.type().info().type_id()));                                                    \
    //                     field["name"] = JSValue(data.type().info().name());                                                                   \
    //                     field["offset"] = JSValue((uint32_t)data.offset()); \
    //                     fields.push(JSValue(field));                                                                                          \
    //                 }                                                                                                                         \
    //                 meta["fields"] = JSValue(fields);                                                                                         \
    //             }                                                                                                                             \
    //             return meta;                                                                                                                  \
    //         }                                                                                                                                     \
    //     };                                                                                                                                        \
    //     g_binders.emplace_back(std::make_unique<ComponentType##Binder>());

    static JSValue StringViewToJSValue(JSContextRef ctx, std::string_view sv) {
        // Create a temporary JSStringRef from the string_view data
        JSStringRef jsString = JSStringCreateWithUTF8CString(sv.data());

        // Create a JSValue from the JSStringRef
        JSValue jsValue = JSValueMakeString(ctx, jsString);

        // Release the temporary JSStringRef to prevent a memory leak
        JSStringRelease(jsString);

        return jsValue;
    }


    // std::string JSValueToStdString(JSContextRef ctx, JSValueRef value) {
    //     // Check if the JSValue is a string
    //     if (!JSValueIsString(ctx, value)) {
    //         return ""; // Or throw an exception
    //     }
    //
    //     // Get the JSStringRef from the JSValue
    //     JSStringRef js_string = JSValueToStringCopy(ctx, value, nullptr);
    //     if (!js_string) {
    //         return "";
    //     }
    //
    //     // Determine the required buffer size for the UTF8 string
    //     size_t utf8_length = JSStringGetMaximumUTF8CStringSize(js_string);
    //
    //     // Create a buffer and get the UTF8 C-string
    //     std::vector<char> buffer(utf8_length);
    //     JSStringGetUTF8CString(js_string, buffer.data(), utf8_length);
    //
    //     // Release the JSStringRef to prevent memory leaks
    //     JSStringRelease(js_string);
    //
    //     // Construct an std::string from the buffer
    //     return std::string(buffer.data());
    // }

    template<class TComponent>
    JSObject JSMetadata(JSContextRef ctx) {
        JSObject meta;
        auto type = entt::resolve<TComponent>();
        if (type) {
            meta["size"] = JSValue((uint32_t) type.size_of());

            auto offsets = GlobalMetadataRegistry::GetMetadataOffsets<TComponent>();

            // 5. Проверка результата
            JSArray fields;
            int i = 0;
            for (auto const &[id, data]: type.data()) {
                JSObject field;

                // // field["type"] = JSValue(getJSDataTypeName(data.type().info().type_id()));                                                    \
                // field["name"] = JSValue(data.type().info().name()/);                                                                   \
                // field["offset"] = JSValue((uint32_t)data.offset());
                //    propInfo.name = godot::StringName(Core::MetaPropertyNamesMap::GetName(type).c_str());

                auto fieldName = MetaPropertyNamesMap::GetName(id);
                JSStringRef name_js_string_ref = JSStringCreateWithUTF8CString(fieldName.c_str());
                field["name"] = JSValueMakeString(ctx, name_js_string_ref);
                JSStringRelease(name_js_string_ref);

                // DEBUG::Log("field.name = " + std::string(type.info().name()));
                std::string type_name = getJSDataTypeName(data.type().info());
                JSStringRef js_string_ref = JSStringCreateWithUTF8CString(type_name.c_str());
                field["type"] = JSValueMakeString(ctx, js_string_ref);
                JSStringRelease(js_string_ref);
                // DEBUG::Log("field.type = " + type_name);

                auto offset = (uint32_t) ((offsets)[i++]);
                field["offset"] = JSValue(offset);
                // DEBUG::Log("field.offset = " + std::to_string(offset));

                // auto offset = data.property("offset");

                // field["offset"] = offset;//JSValue((uint32_t)data.offset());
                // field["offset"] = JSValue((uint32_t)data.as_data().offset());
                //                    field["type"] = JSValue(data.prop("name"_hs).cast<std::string>());
                //                    field["type"] = JSValue(ECS::MetaPropertyNamesMap::GetName(type.data().).c_str());
                fields.push(JSValue(field));
            }
            meta["fields"] = JSValue(fields);
        }
        return meta;
    }
}

//void QWE() {
//
//    Wudgine::JSBridge::g_binders.emplace_back(std::make_unique<ComponentNamespace##_##ComponentName##Binder > ());
//}


// Helper function to create a JS ArrayBuffer from raw data.
static ultralight::JSValue CreateSimpleFloatBuffer(JSContextRef ctx, float first_value, float second_value) {
    // Use a vector to manage memory for our test data.
    std::vector<float> data = {first_value, second_value};

    // We get a raw pointer to the data and its size in bytes.
    void* ptr = data.data();
    size_t size = data.size() * sizeof(float);

    // Create a new buffer on the heap that will be managed by a finalizer.
    char* new_buffer = new char[size];
    std::memcpy(new_buffer, ptr, size);

    // Create the JSValue, passing a finalizer to free the memory.
    // This is crucial for memory safety.
    return {JSObjectMakeArrayBufferWithBytesNoCopy(
        ctx,
        new_buffer,
        size,
        [](void* buffer, void* context) {
            delete[] static_cast<char*>(buffer);
        },
        nullptr,
        nullptr
    )};
}


template<class TComponent>
ultralight::JSValue CreateBuffer(JSContextRef ctx, entt::registry &registry) {
    auto& storage = registry.storage<TComponent>();
    size_t count = storage.size();

    if (count == 0) {
        return {JSObjectMakeArrayBufferWithBytesNoCopy(ctx, nullptr, 0, nullptr, nullptr, nullptr)};
    }

    // 1. Allocate a new, contiguous buffer for all valid components.
    size_t total_size = count * sizeof(TComponent);
    char* new_buffer = new char[total_size];

    // 2. Iterate over only the valid components and copy them one by one.
    size_t offset = 0;
    auto view = registry.view<TComponent>();
    for(auto entity: view) {
        TComponent component = registry.get<TComponent>(entity);
        std::memcpy(new_buffer + offset, &component, sizeof(TComponent));
        offset += sizeof(TComponent);
    };

    // 3. Create the JS ArrayBuffer with the new buffer and a finalizer.
    return {JSObjectMakeArrayBufferWithBytesNoCopy(
        ctx,
        new_buffer,
        total_size,
        [](void* buffer, void* context) {
            delete[] static_cast<char*>(buffer);
    },
    nullptr,
        nullptr
    )};
}

static char* new_buffer;



template<class TComponent>
ultralight::JSValue CreateBuffer5(JSContextRef ctx, entt::registry &registry) {
    void *ptr = registry.storage<TComponent>().raw();

    auto& storage = registry.storage<TComponent>();

    auto view = registry.view<TComponent>();
    entt::entity entity;
    for(auto entity_: view) {
        entity = entity_;
        Gameplay::ScreenPosition screen_position = registry.get<TComponent>(entity);
        DEBUG::Log("C++ DEBUG: First float from entt: x = " + std::to_string(screen_position.x) + "; y = " + std::to_string(screen_position.y));
    }
    size_t index = storage.index(entity);

    // Use the index to get a reference to the component
    // MyComponent& component = storage.at(index);

    // To get a pointer to the component within the raw buffer,
    // you can use the raw() method along with the index.
    void* raw_buffer_ptr = storage.raw();
    void* component_ptr = static_cast<char*>(raw_buffer_ptr) + index * sizeof(TComponent);

    return {JSObjectMakeArrayBufferWithBytesNoCopy(
        ctx,
        component_ptr,
        sizeof(TComponent),
        [](void* buffer, void* context) {
            // std::free(buffer); // Освобождаем выровненный буфер
    },
    nullptr,
        nullptr
    )};

    // void* raw_ptr = registry.storage<TComponent>().raw();
    // // 2. Получаем внутренний "плотный" массив сущностей
    // const auto& packed_entities = registry.storage<TComponent>().packed();
    //
    // // 3. Ищем нашу сущность в плотном массиве
    // auto it = std::find(packed_entities.begin(), packed_entities.end(), entity);
    //
    // if (it != packed_entities.end()) {
    //     // 4. Вычисляем индекс и смещение
    //     size_t index = std::distance(packed_entities.begin(), it);
    //     size_t offset_in_bytes = index * sizeof(TComponent);
    //
    //     // 5. Получаем указатель на наш компонент
    //     void* component_ptr = static_cast<char*>(raw_ptr) + offset_in_bytes;
    //
    //
    //     // ... теперь component_ptr - это указатель на начало компонента в буфере
    // }
    //
    // // if (ptr) {
    // //     float* data = static_cast<float*>(ptr);
    // //     DEBUG::Log("C++ DEBUG: First float from entt: " + std::to_string(data[0]));
    // //     auto view = registry.view<TComponent>();
    // //
    // //     for(auto entity: view) {
    // //         Gameplay::ScreenPosition screen_position = registry.get<TComponent>(entity);
    // //         DEBUG::Log("C++ DEBUG: First float from entt: x = " + std::to_string(screen_position.x) + "; y = " + std::to_string(screen_position.y));
    // //     }
    // // }
    //     size_t size = sizeof(Gameplay::ScreenPosition);
    //
    // if (new_buffer == nullptr) {
    //     const Gameplay::ScreenPosition component(223,412);// = registry.get<ScreenPosition>(entity);
    //
    //     // 4. Allocate new, managed memory on the heap.
    //     // This memory is owned by this function and will be managed explicitly.
    //     new_buffer = new char[size];
    //
    //     // 5. Copy the data from the entt component into the new buffer.
    //     std::memcpy(new_buffer, &component, size);
    //     // 3. Define the size of the single component's buffer.
    // }
    // size_t count = registry.storage<TComponent>().size();
    //
    // if (count == 0) {
    //     return {JSObjectMakeArrayBufferWithBytesNoCopy(ctx, nullptr, 0, nullptr, nullptr, nullptr)};
    // }
    //
    // // void *ptr = registry.storage<TComponent>().raw();
    // // size_t size = count * sizeof(TComponent);
    //
    //
    //
    // // // Выделение памяти с выравниванием по 8 байт
    // // void* aligned_ptr = std::aligned_alloc(8, size);
    //
    // // // Копирование данных
    // // std::memcpy(aligned_ptr, ptr, size);
    //
    // return {JSObjectMakeArrayBufferWithBytesNoCopy(
    //     ctx,
    //     new_buffer,
    //     size,
    //     [](void* buffer, void* context) {
    //         // std::free(buffer); // Освобождаем выровненный буфер
    // },
    // nullptr,
    //     nullptr
    // )};
}
//
// template<class TComponent>
// ultralight::JSValue CreateBuffer3(JSContextRef ctx, entt::registry &registry) {
//     size_t count = registry.storage<TComponent>().size();
//
//     if (count == 0) {
//         return {JSObjectMakeArrayBufferWithBytesNoCopy(ctx, nullptr, 0, nullptr, nullptr, nullptr)};
//     }
//
//     void *ptr = registry.storage<TComponent>().raw();
//     size_t size = count * sizeof(TComponent);
//
//     // 1. Выделяем память с выравниванием по 8 байт
//     void* aligned_ptr = aligned_alloc(8, size);
//     if (!aligned_ptr) {
//         return {JSObjectMakeArrayBufferWithBytesNoCopy(ctx, nullptr, 0, nullptr, nullptr, nullptr)};
//     }
//
//     // 2. Копируем данные из entt в выровненный буфер
//     std::memcpy(aligned_ptr, ptr, size);
//
//     // 3. Возвращаем JSValue с новым, выровненным буфером.
//     //    Используем кастомный финализатор для освобождения памяти.
//     return {JSObjectMakeArrayBufferWithBytesNoCopy(
//         ctx,
//         aligned_ptr,
//         size,
//         [](void* buffer, void* context) {
//             std::free(buffer);
//     },
//     nullptr,
//         nullptr
//     )};
// }

// template<class TComponent>
// ultralight::JSValue CreateBuffer2(JSContextRef ctx, entt::registry &registry) {
//     // return CreateSimpleFloatBuffer(ctx, 123, 111);
//     void *ptr = registry.storage<TComponent>().raw();
//     size_t size = registry.storage<TComponent>().size() * sizeof(TComponent);
//     DEBUG::Log("CHECKLADASD sizeof(TComponent) = " + std::to_string(sizeof(TComponent)) + "; size = " + std::to_string(size));
//
//     return {JSObjectMakeArrayBufferWithBytesNoCopy(ctx, ptr, size, nullptr, nullptr, nullptr)};
//
//     // constexpr size_t offset_x = offsetof(Gameplay::Position, x);
//     //
//     // // Получаем указатель на первый элемент 'x' в массиве
//     // float* first_x_ptr = static_cast<float*>(static_cast<void*>(static_cast<char*>(ptr) + offset_x));
//     //
//     // // Читаем значение первого элемента
//     // float first_x_value = *first_x_ptr;
//     //         DEBUG::Log("first_x_value = " + std::to_string(first_x_value));
//     //
//     // // Теперь, чтобы прочитать следующие значения, нужно учесть смещение
//     // // на размер всего компонента (sizeof(TComponent))
//     // // for (size_t i = 0; i < size; ++i) {
//     // //     float* current_x_ptr = static_cast<float*>(static_cast<void*>(static_cast<char*>(ptr) + i * sizeof(Gameplay::Position) + offset_x));
//     // //     float current_x_value = *current_x_ptr;
//     // //     // Делаем что-то с current_x_value
//     // // }
//     //
//     // if (ptr && size > 0) {
//     //     Gameplay::ScreenPosition* pos_array = static_cast<Gameplay::ScreenPosition*>(ptr);
//     //
//     //     // Доступ к полю x первого элемента
//     //     float first_x = pos_array[0].x;
//     //
//     //     // Доступ к каждому элементу
//     //     for (size_t i = 0; i < size; ++i) {
//     //         float current_x = pos_array[i].x;
//     //         float current_y = pos_array[i].y;
//     //         DEBUG::Log("first_x = " + std::to_string(first_x));
//     //         // ...
//     //     }
//     // }
//
//     return {JSObjectMakeArrayBufferWithBytesNoCopy(ctx, ptr, size, nullptr, nullptr, nullptr)};
// }


#define STRINGIFY_MACRO(x) #x

#define REGISTER_JS_COMPONENT_WITH_NAMESPACE(ComponentNamespace, ComponentName) \
    struct ComponentNamespace##_##ComponentName##Binder : Wudgine::JSBridge::iJSComponentDescriptor { \
        std::string Name() const override { return #ComponentNamespace "::" #ComponentName; }            \
        ultralight::JSValue CreateBuffer(JSContextRef ctx, entt::registry& registry) const override { \
            return CreateBuffer<ComponentNamespace::ComponentName>(ctx, registry); \
        }                                                                          \
        ultralight::JSObject Metadata(JSContextRef ctx) const override {                                                                                              \
            return Wudgine::JSBridge::JSMetadata<ComponentNamespace::ComponentName>(ctx);                                                                                                                  \
        }                                                                       \
    };                                                                             \
    static Wudgine::JSBridge::GlobalRegistrar<ComponentNamespace##_##ComponentName##Binder> global_registrar##ComponentNamespace##_##ComponentName(#ComponentNamespace "::" #ComponentName);
