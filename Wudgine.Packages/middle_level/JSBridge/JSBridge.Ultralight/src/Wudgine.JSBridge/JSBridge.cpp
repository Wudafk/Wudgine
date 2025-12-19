#include "Wudgine.JSBridge/AsyncGit.h"
#include "Wudgine.JSBridge/JSBridge.hpp"
// #include "Wudgine.Shell/WudgineShell.hpp"
#include <Ultralight/JavaScript.h>

#include "ECS/Library/ECSStages.hpp"
#include "Wudgine.Core/LibraryModule.hpp"
#include "Wudgine.JSBridge.ECS/System/JSSystemManager.hpp"

using namespace Wudgine::JSBridge;

// JSBridge::JSBridge(std::shared_ptr<Wudgine::Shell::WudgineShell> wudgineShell) : m_wudgineShell(wudgineShell) {
// }

JSBridge::JSBridge() {
}

JSValue GetArrayBufferFromJSValue(JSContextRef ctx, JSValueRef valueRef) {
    if (JSValueIsObject(ctx, valueRef)) {
        if (JSValueIsArray(ctx, valueRef)) {
            JSObjectRef obj = JSValueToObject(ctx, valueRef, nullptr);
            // This returns a new JSValue from the native object, effectively unwrapping it
            return JSValue(obj);
        }
    }
    return JSValue();
}

// ultralight::JSValue getComponent(ultralight::JSContext* context, ultralight::JSObject& thisObject, int argc, const ultralight::JSValue* args) {
//     if (argc < 2 || !args[0].IsNumber() || !args[1].IsNumber()) {
//         return ultralight::JSValueUndefinedTag(); // Некорректные аргументы
//     }
//
//     auto entityId = args[0].ToInteger();
//     auto componentTypeId = args[1].ToInteger();
//
//     // Замените на ваш реальный реестр EnTT
//     // entt::registry& registry = getMyGameRegistry();
//     entt::registry registry;
//
//     if (registry.all_of(entityId))
//
//     // Проверка, есть ли компонент у сущности
//     // Здесь вам понадобится какая-то система для маппинга componentTypeId на реальные типы компонентов.
//     // Например, можно использовать std::map<int, std::function<ultralight::JSValue(entt::registry&, entt::entity)>>
//     if (auto it = componentMappers.find(componentTypeId); it != componentMappers.end()) {
//         return it->second(registry, static_cast<entt::entity>(entityId));
//     }
//
//     return ultralight::JSValueNullTag(); // Компонент не найден
// }

void OpenPlugin(RefPtr<View> view, const std::string& pluginId, const std::string& scriptUrl) {
    // ...
    // Вызываем JS-функцию в хост-View:

    std::string code = "window.Editor.openPlugin('" + pluginId + "', '" + scriptUrl + "');";
    view->EvaluateScript(code.c_str());
}



void RegisterContextMenuHelper(RefPtr<View> view) {
    // Этот скрипт регистрирует функцию 'dispatchContextMenu' в глобальной области видимости JS
    const char* js_definition = R"SCRIPT(
            console.log("2 LLALAL SCRIPT");
        window.dispatchContextMenu = function dispatchContextMenu(x, y) {
            const target = document.elementFromPoint(x, y);
            if (target) {
                const evt = new MouseEvent('contextmenu', {
                    bubbles: true,
                    cancelable: true,
                    button: 2,
                    buttons: 0,
                    clientX: x,
                    clientY: y
                });
                target.dispatchEvent(evt);
                // Предотвращение нативного меню браузера
                evt.preventDefault();
            }
            console.log("huh x = " + x + "; y = " + y);
        }
    )SCRIPT";

    view->EvaluateScript(ultralight::String(js_definition));
    std::cout << "1 LLALAL SCRIPT" << std::endl;

}


void JSBridge::SetAppJsObject(std::function<void(RefPtr<View>)> onSetupViewCallback) {
    this->m_onSetupViewCallback = std::move(onSetupViewCallback);
}

void JSBridge::SetupView(RefPtr<View> view) {

    RegisterContextMenuHelper(view);

    RefPtr<JSContext> context = view->LockJSContext();
    this->m_ctx = context;

    SetJSContext(context->ctx());


    JSObject global = JSGlobalObject();

    JSObject wudgineBridge = JSObject();

    // global["App"] = m_appJsObject;

    // The corrected way to bind a C++ function with a return value
    wudgineBridge["getContiguousBuffers"] = JSCallbackWithRetval(
        [view, this, context](const JSObject &thisObject, const JSArgs &args) {
            auto res = GetContiguousBuffers(*m_entityManager->getRegistry(), view.get(), thisObject, args);
            JSValueRef jsValueRef = res;
            // DEBUG::Log(std::string("2 getContiguousBuffers = res ") + JSValueToStdString(context->ctx(), jsValueRef));

            return res;
        }
    );

    wudgineBridge["getComponent"] = JSCallbackWithRetval(
        [view, this, context](const JSObject &thisObject, const JSArgs &args) {
            auto res = GetContiguousBuffers(*m_entityManager->getRegistry(), view.get(), thisObject, args);
            JSValueRef jsValueRef = res;
            // DEBUG::Log(std::string("2 getContiguousBuffers = res ") + JSValueToStdString(context->ctx(), jsValueRef));

            return res;
        }
    );

    // Build metadata from the g_binders vector
    JSObject metadata = JSObject();
    for (const auto &binder: g_binders) {
        metadata[binder->Name().c_str()] = JSValue(binder->Metadata(context->ctx()));
    }
    DEBUG::Log(std::string("meta = ") + JSValueToStdString(context->ctx(), JSValue(metadata)));
    DEBUG::Log(std::string("g_binders = ") + std::to_string(g_binders.size()));

    wudgineBridge["componentMetadata"] = JSValue(metadata);

    wudgineBridge["onAppReady"] = JSCallback([this](const JSObject &thisObject, const JSArgs &args) {
        // Set a flag on the C++ side when the JS app is ready
        // (You'll need to define a global flag somewhere in your C++ code)

        //TODO:: Нужна ли здесь зависимость на WudgineShell? Точно isAppReady необходимо? Вроде бы нет. Вроде бы это нужно было для проверки
        // m_wudgineShell->isAppReady = true;
        // DEBUG::Log("2 YES onAppReady m_wudgineShell->isAppReady = " + std::to_string(m_wudgineShell->isAppReady));
    });

    wudgineBridge["getNativeArrayBuffer"] = JSCallbackWithRetval(
        [view, this, context](const JSObject &thisObject, const JSArgs &args) {
            DEBUG::Log("1 [LASTCHECK]");
            if (!args.empty() && args[0].IsObject()) {
                DEBUG::Log("2 [LASTCHECK]");
                JSValueRef argRef = args[0];

                return GetArrayBufferFromJSValue(context->ctx(), argRef);
            }
            return JSValue();
        }
    );

    JSObject ecs = JSObject();


    ecs["AddSystem"] = JSCallback(
        [context](const JSObject &thisObject, const JSArgs &args) {
            // 1. Получаем низкоуровневые JSValueRef аргументы из JSArgs
            // JSArgs::Size() соответствует argumentCount
            size_t argumentCount = args.size();

            // JSArgs::Data() возвращает const JSValue* — массив аргументов Ultralight,
            // который совпадает с JSValueRef* (поскольку JSValue в Ultralight — это обертка над JSValueRef)
            const JSValueRef *arguments = reinterpret_cast<const JSValueRef *>(args.data());

            JSValueRef exception = nullptr;

            // 2. Вызываем вашу низкоуровневую C-функцию
            // NOTE: AddSystem_JS уже обрабатывает exception и возвращает JSValueRef,
            // но поскольку мы внутри JSCallback (который ожидает void), мы игнорируем возвращаемое значение.
            AddSystem_JS(
                context->ctx(), // JSContextRef
                thisObject, // JSObjectRef function (не используется в AddSystem_JS, но передается по контракту)
                thisObject, // JSObjectRef thisObject
                argumentCount,
                arguments,
                &exception
            );

            // Если возникло исключение, его можно обработать здесь (например, записать в лог)
            if (exception != nullptr) {
                DEBUG::Log("Exception during AddSystem_JS call.");
            }
        }
    );

    wudgineBridge["ECS"] = JSValue(ecs);

    JSObject editor = JSObject();

    editor["OpenPlugin"] = JSCallback(
        [view, context](const JSObject &thisObject, const JSArgs &args) {
            JSValueRef exception = nullptr;

            // 2. Получаем второй аргумент: systemFullName (string)
            std::string id;
            if (JSValueIsString(context->ctx(), args[0])) {
                JSStringRef jsString = JSValueToStringCopy(context->ctx(), args[0], &exception);
                // Преобразование JSStringRef в std::string (нужна вспомогательная функция)
                id = ConvertJSString(jsString);
                JSStringRelease(jsString);
            }
            std::string url;
            if (JSValueIsString(context->ctx(), args[1])) {
                JSStringRef jsString = JSValueToStringCopy(context->ctx(), args[1], &exception);
                // Преобразование JSStringRef в std::string (нужна вспомогательная функция)
                url = ConvertJSString(jsString);
                JSStringRelease(jsString);
            }

            OpenPlugin(view, id, url);
        }
    );
    wudgineBridge["Editor"] = JSValue(editor);

    global["WudgineBridge"] = JSValue(wudgineBridge);

    if (m_onSetupViewCallback) {
        m_onSetupViewCallback(view);
    }

    API::RegisterGitAPI(view);
}

//
// static Wudgine::LibraryModule library __attribute__((used))({
//     .stages = {
//         { Wudgine::Stages::Register, []() {
// std::cout << "in JSBridge Registered component: " << std::endl;
//             // Вызываем дочерние стадии, чтобы запустить их логику
//         }},
//         { Wudgine::Stages::RegisteringComponentRegistrationHandlers, []() {
//             // Здесь будет логика регистрации обработчиков
//             // ...
//
//             // REGISTER_JS_COMPONENT_WITH_NAMESPACE(Gameplay, Position);
//             // REGISTER_JS_COMPONENT_WITH_NAMESPACE(ECS, RectTransform);
//         }},
//         { Wudgine::Stages::ComponentRegistration, []() {
//             // Здесь будет логика регистрации компонентов
//
//
//             // ECS::ComponentHandler<Gameplay::Position>::RegisterMeta();
//             // ECS::ComponentHandler<Gameplay::Rotation>::RegisterMeta();
//             // ECS::ComponentHandler<Gameplay::Name>::RegisterMeta();
//         }}
//     },
//     .unregister = []() {
//         // Логика разрегистрации для горячей перезагрузки
//         // ...
//     },
// });
