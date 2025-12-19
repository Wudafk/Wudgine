#pragma once;

#include <Ultralight/Ultralight.h>
#include <AppCore/JSHelpers.h>
#include <entt/entt.hpp>
#include <typeindex>
#include <unordered_map>
#include "ECS/api/iComponent.hpp"
#include "ECS/Entity/EntityManager.hpp"
#include "Gameplay/components/Position.hpp"
#include "iJSComponentDescriptor.hpp"
#include "ECS/components/RectTransform.hpp"


// Ваши компоненты
//struct Position : ECS::iComponent {
//    float x, y;
//
//    JSObject Metadata() const override {
//        JSObject meta;
//        meta["offset"] = JSValue(0);
//        meta["size"] = JSValue((uint32_t) sizeof(Position));
//        return meta;
//    }
//};

namespace Wudgine::Shell {
    class WudgineShell;
}

struct Health {
    int value;
};

//// Метаданные для JS, чтобы знать смещения и размеры
//struct ComponentMetadata {
//    size_t offset;
//    size_t size;
//};
using namespace ultralight;




namespace Wudgine::JSBridge {



    std::string JSValueToStdString(JSContextRef ctx, JSValueRef value) {
        // Check if the JSValue is a string
        if (!JSValueIsString(ctx, value)) {
            return ""; // Or throw an exception
        }

        // Get the JSStringRef from the JSValue
        JSStringRef js_string = JSValueToStringCopy(ctx, value, nullptr);
        if (!js_string) {
            return "";
        }

        // Determine the required buffer size for the UTF8 string
        size_t utf8_length = JSStringGetMaximumUTF8CStringSize(js_string);

        // Create a buffer and get the UTF8 C-string
        std::vector<char> buffer(utf8_length);
        JSStringGetUTF8CString(js_string, buffer.data(), utf8_length);

        // Release the JSStringRef to prevent memory leaks
        JSStringRelease(js_string);

        // Construct an std::string from the buffer
        return std::string(buffer.data());
    }

    JSValue GetContiguousBuffers(entt::registry& registry, View *caller, const JSObject &thisObject, const JSArgs &args) {
        auto context = caller->LockJSContext();
        JSObject buffers;

        // The args[0] here will be the JSArray passed from JavaScript
        if (!args.empty() && args[0].IsArray()) {

            JSArray componentFullNames = JSArray(args[0]);

            // Iterate through the array of names received from JS.
            for (unsigned int i = 0; i < componentFullNames.length(); ++i) {

                JSValue nameValue = componentFullNames[i].ToString();
                JSValueRef nameRef = nameValue;

                if (nameValue.IsString()) {
                    std::string componentFullName = nameValue.ToString().operator String().utf8().data();

                    // Find the correct binder using the name from JavaScript.
                    auto it = g_bindersMap.find(componentFullName);

                    if (it != g_bindersMap.end()) {
                        const auto& binder = it->second;
                        auto buffer = binder->CreateBuffer(context->ctx(), registry);
                        // Use the binder to create the ArrayBuffer for this specific component.
                        buffers[binder->Name().c_str()] = buffer;
                    } else {
                        // Handle case where component name is not found.
                        printf("Component binder not found for name: %s\n", componentFullName.c_str());
                    }
                }
            }
        }

        // for (const auto &binder: g_binders) {
        //     buffers[binder->Name().c_str()] = binder->CreateBuffer(context->ctx(), registry);
        // }

        // Пример: добавление списка сущностей
        JSArray entityIds;
        for (auto entity: registry.view<entt::entity>()) {
            entityIds.push(JSValue((int) entity));
        }
        buffers["entities"] = JSValue(entityIds);

        return {buffers};
    }

//// Функция для передачи нескольких указателей
//// Теперь она принимает контекст JS напрямую.
//JSValue GetContiguousBuffers(ultralight::View *caller, const JSObject &thisObject, const JSArgs &args) {
//    auto context = caller->LockJSContext();
//
//    auto view = g_registry.view<Position, Health>();
//
//    // Получаем указатели и размеры для каждого компонента
//    void *pos_ptr = g_registry.storage<Position>().raw();
//    size_t pos_size = g_registry.storage<Position>().size() * sizeof(Position);
//
//    void *health_ptr = g_registry.storage<Health>().raw();
//    size_t health_size = g_registry.storage<Health>().size() * sizeof(Health);
//
//    // Создаем JS-объект для хранения буферов
//    JSObject buffers = JSObject();
//
//    // Используем правильную функцию для создания ArrayBuffer без копирования
//    JSValue posBuffer = JSObjectMakeArrayBufferWithBytesNoCopy(
//            context->ctx(),
//            pos_ptr,
//            pos_size,
//            nullptr, // The deallocator function, set to NULL for no-copy
//            nullptr, // The context for the deallocator
//            nullptr  // Exception pointer
//    );
//
//    JSValue healthBuffer = JSObjectMakeArrayBufferWithBytesNoCopy(
//            context->ctx(),
//            health_ptr,
//            health_size,
//            nullptr, // The deallocator function, set to NULL for no-copy
//            nullptr, // The context for the deallocator
//            nullptr  // Exception pointer
//    );
//
//    buffers["Position"] = posBuffer;
//    buffers["Health"] = healthBuffer;
//
//    // **CORRECTED:** Create an empty JSArray and populate it
//    JSArray entityIds;
//    for (entt::entity entity: view) {
//        entityIds.push(JSValue((int) entity));
//    }
//    buffers["entities"] = JSValue(entityIds);
//
//    return JSValue(buffers);
//}

    void SendEntitySelection(entt::registry &registry) {

    }


    class JSBridge {
    public:

        JSBridge();
        // JSBridge(std::shared_ptr<Wudgine::Shell::WudgineShell> wudgineShell);

        void SetEntityManager(std::shared_ptr<ECS::EntityManager> entityManager) {
            m_entityManager = entityManager;
        }

        void SetupView(RefPtr<View> view);

        void SetAppJsObject(std::function<void(RefPtr<View>)> onSetupViewCallback);
    private:
        RefPtr<JSContext> m_ctx;

        std::function<void(RefPtr<View>)> m_onSetupViewCallback;

        std::shared_ptr<ECS::EntityManager> m_entityManager;
        std::shared_ptr<Wudgine::Shell::WudgineShell> m_wudgineShell;
    };

}