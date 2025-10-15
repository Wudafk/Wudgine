
#include "Wudgine.Core/LibraryModule.hpp"

#include "ECS/Component/ComponentMacros.hpp"
#include "ECS/Component/ComponentDispatcher.hpp"
#include "ECS/Component/ComponentHandler.hpp"
#include "ECS/components/Parent.hpp"
#include "ECS/Library/ECSStages.hpp"
#include "Wudgine.Core/Library/EngineStages.hpp"



// Your subscription using the macro.
// SUBSCRIBE_TO_COMPONENT_REGISTRATION([](auto component_type_tag) {
//     // Extract the compile-time type from the tag.
//     // using ComponentType = decltype(component_type_tag)::type;
//     //
//     // std::cout << "in JSBridge Registered component: " << typeid(ComponentType).name() << std::endl;
//
//     // Call your function with the correctly deduced type.
//     // Ensure `js_context` and `ecs_registry` are accessible here.
//     // CreateBuffer<ComponentType>(js_context, ecs_registry);
// });


Wudgine::LibraryModule ecs_library ({
    .stages = {
        { Wudgine::Stages::Register, []() {
std::cout << "sd wwww qq www in JSBridge Registered component: " << std::endl;
            // Вызываем дочерние стадии, чтобы запустить их логику

            Wudgine::RunStage(Wudgine::Stages::RegisteringComponentRegistrationHandlers);
            Wudgine::RunStage(Wudgine::Stages::ComponentRegistration);
            RunComponentRegistrationHandlerDeferredSubscriptions();
        }},
        { Wudgine::Stages::RegisteringComponentRegistrationHandlers, []() {
            // Здесь будет логика регистрации обработчиков
            // ...


            // REGISTER_JS_COMPONENT_WITH_NAMESPACE(Gameplay, Position);
            // REGISTER_JS_COMPONENT_WITH_NAMESPACE(ECS, RectTransform);
        }},
        { Wudgine::Stages::ComponentRegistration, []() {
            // Здесь будет логика регистрации компонентов

            // ECS::ComponentHandler<Gameplay::Rotation>::RegisterMeta();
            // ECS::ComponentHandler<Gameplay::Name>::RegisterMeta();
        }}
    },
    .unregister = []() {
        // Логика разрегистрации для горячей перезагрузки
        // ...
    },
});

// // Tie your static object to the linker-visible symbol.
// // This function references the static object's constructor.
// extern "C" void _jsbridge_init_() {
//     (void)js_bridge_library; // Forces a reference to the static object.
// }

// Force the linker to include the symbol, which brings in the code for _jsbridge_init_(),
// and thus, the static constructor of js_bridge_library.
// FORCE_LINK_SYMBOL(_jsbridge_init_);
