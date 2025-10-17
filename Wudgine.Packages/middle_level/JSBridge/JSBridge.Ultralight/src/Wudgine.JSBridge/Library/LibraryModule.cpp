#include "ECS/Component/ComponentHandler.hpp"
#include "ECS/Component/ComponentMacros.hpp"
#include "ECS/components/RectTransform.hpp"
#include "ECS/Library/ECSStages.hpp"
#include "Gameplay/components/Name.hpp"
#include "Gameplay/components/Position.hpp"
#include "Gameplay/components/Rotation.hpp"
#include "Wudgine.Core/LibraryModule.hpp"
#include "Wudgine.Core/Library/EngineStages.hpp"
#include "Wudgine.JSBridge/iJSComponentDescriptor.hpp"
#include "Wudgine.JSBridge/Library/LibraryModule.hpp"
// #include "Wudgine.JSBridge/Library/LibraryModule.hpp"
#include "Wudgine.JSBridge/compiler_utils.h"
#include <entt/entt.hpp>

#include "Gameplay/components/ScreenPosition.hpp"

using namespace ECS;
using namespace Gameplay;

struct JSCallback {
    template<typename T>
    void operator()() const {
        // Здесь T - это ваш ComponentType, полученный от диспетчера.
        std::cout << "LAST sdasda222 2 QQWE EE  in JSBridge Registered component: " << typeid(T).name() << std::endl;
        // CreateBuffer<T>(js_context, ecs_registry);
    }
};


template<typename T>
struct JSComponentBinder : public Wudgine::JSBridge::iJSComponentDescriptor {
    [[nodiscard]] std::string Name() const override { return std::string(T::iComponentId::id); }

    ultralight::JSValue
    CreateBuffer(JSContextRef ctx, entt::registry &registry) const override {
        return ::CreateBuffer<T>(ctx, registry);
    }

    ultralight::JSObject Metadata(JSContextRef ctx) const override {
        return Wudgine::JSBridge::JSMetadata<T>(ctx);
    }
};

template<typename T>
class JSComponentHandler {
public:
    static void Register() {
        // struct UNIQUE_VAR_NAME(_JSComponentHandler) : public JSComponentBinder<T> {
        struct Concrete_JSComponentHandler : public JSComponentBinder<T> {
        };
        Wudgine::JSBridge::GlobalRegistrar<JSComponentBinder<T>>::template Register<JSComponentBinder<T>>(T::iComponentId::id.to_string());
    }
};

Wudgine::LibraryModule js_bridge_library({
    .stages = {
        {
            Wudgine::Stages::Register, []() {
                std::cout << "q w qq www in JSBridge Registered component: " << std::endl;
                // Вызываем дочерние стадии, чтобы запустить их логику
            }
        },
        {
            Wudgine::Stages::RegisteringComponentRegistrationHandlers, []() {
                // Здесь будет логика регистрации обработчиков
                // ...


                // struct Gameplay_PositionBinder : Wudgine::JSBridge::iJSComponentDescriptor {
                //     std::string Name() const override { return "Gameplay" "::" "Position"; }
                //
                //     ultralight::JSValue CreateBuffer(JSContextRef ctx, entt::registry &registry) const override {
                //         return CreateBuffer<Gameplay::Position>(ctx, registry);
                //     }
                //
                //     ultralight::JSObject Metadata(JSContextRef ctx) const override {
                //         return Wudgine::JSBridge::JSMetadata<Gameplay::Position>(ctx);
                //     }
                // };
                // static Wudgine::JSBridge::GlobalRegistrar<Gameplay_PositionBinder> global_registrarGameplay_Position(
                //     "Gameplay" "::" "Position");;
                // JSComponentHandler<Gameplay::Position>::Register();
                // JSComponentHandler<ECS::RectTransform>::Register();
                JSComponentHandler<Gameplay::ScreenPosition>::Register();
                // REGISTER_JS_COMPONENT_WITH_NAMESPACE(Gameplay, Position);
                // REGISTER_JS_COMPONENT_WITH_NAMESPACE(ECS, RectTransform);

                // static struct registration_linker145590887 {
                //     static void Subscriber145590886() {
                //         ComponentSubscriberRegistry::subscribe([=](entt::meta_type type) {
                //             if (type) {
                //                 callTemplatedFunction(type, [](auto component_type_tag) {
                //                     using ComponentType = decltype(component_type_tag)::type;
                //                     std::cout << "QQWE EE  in JSBridge Registered component: " << typeid(
                //                         ComponentType).name() << std::endl;
                //                 });
                //             }
                //         });
                //     };
                //     registration_linker145590887() {
                //     std::cout << "-4 sdasda222 2 QQWE EE  in JSBridge Registered component: " << std::endl;
                //
                //         QWE::get_deferred_subscriptions().push_back(&Subscriber145590886);
                //     std::cout << "-3 sdasda222 2 QQWE EE  in JSBridge Registered component: " << std::to_string(QWE::get_deferred_subscriptions().size()) << std::endl;
                //
                //     }
                // } registration_linker145590887_instance;;;
                //     std::cout << "1 sdasda222 2 QQWE EE  in JSBridge Registered component: " << std::endl;


                struct registration_linker145590887 {
                    static void Subscriber145590886() {
                        std::cout << "w -1 LAST NO??" << std::endl;

                        ComponentSubscriberRegistry::subscribe([=](entt::id_type idType) {
                            // 1. Используем entt::resolve() для получения meta_type из runtime-id
                            // 2. Используем entt::meta_type для получения информации о типе
                            // Имя (name) - это безопасный способ получить строку во время выполнения
                            // std::cout << "Registered component with ID: " << metaType.info().name() <<
                            //         std::endl;
                            // std::function<void(void *callback_ptr)>;

                            DEBUG::Log("А НУ ЧО 1?");
                            // Запускаем диспетчер, который вызовет наш коллбэк с правильным типом.
                            JSCallback callback_instance;
                            DEBUG::Log("А НУ ЧО 2?");

                            // callTemplatedFunction(idType, callback_instance);
                            DEBUG::Log("А НУ ЧО 3?");

                            // callTemplatedFunction(metaType.id(), [](auto component_type_tag) {
                            //     std::cout << "2 GGG LAST NO??" << std::endl;
                            //
                            //     using ComponentType = decltype(component_type_tag)::type;
                            //     std::cout <<
                            //             "LAST sdasda222 2 QQWE EE  in JSBridge Registered component: " <<
                            //             typeid(ComponentType).name() << std::endl;
                            // });

                            // auto qwe = metaType::type;
                            //
                            // JSContextRef js_context = /* ваш контекст */;
                            // entt::registry ecs_registry = /* ваша ECS-система */;
                            //
                            // ultralight::JSValue buffer = entt::visit(
                            //     AllComponents{},
                            //     [&](auto info) {
                            //         using ComponentType = decltype(info)::type;
                            //         if (entt::type_id<ComponentType>() == type_id) {
                            //             return CreateBuffer<ComponentType>(js_context, ecs_registry);
                            //         }
                            //         return ultralight::JSValue();
                            //     });

                            // // Приводим void* к нашему тегу
                            // using Tag = decltype(*static_cast<ComponentTypeTag<void> *>(tag_ptr));
                            // using CleanTag = std::remove_reference_t<Tag>;
                            // using ComponentType = typename CleanTag::type;
                            //
                            // std::cout << "LAST sdasda222 2 QQWE EE  in JSBridge Registered component: "
                            //         << ComponentType::id << std::endl;
                        });

                        // ComponentSubscriberRegistry::subscribe([=](entt::id_type type_id) {
                        //     std::cout << "LAST NO??" << std::endl;
                        //     if (type_id) {
                        //         std::cout << "1 GGG LAST NO??" << std::endl;
                        //
                        //
                        //         callTemplatedFunction(type_id, [](auto component_type_tag) {
                        //             std::cout << "2 GGG LAST NO??" << std::endl;
                        //
                        //             using ComponentType = decltype(component_type_tag)::type;
                        //             std::cout <<
                        //                     "LAST sdasda222 2 QQWE EE  in JSBridge Registered component: " <<
                        //                     typeid(ComponentType).name() << std::endl;
                        //         });
                        //
                        //     }
                        // });
                    };
                    registration_linker145590887() { Subscriber145590886(); }
                } registration_linker145590887_instance;;;

                //// Your subscription using the macro.
                // SUBSCRIBE_TO_COMPONENT_REGISTRATION([](auto component_type_tag) {
                //     // Extract the compile-time type from the tag.
                //     using ComponentType = decltype(component_type_tag)::type;
                //     //
                //     std::cout << "LAST sdasda222 2 QQWE EE  in JSBridge Registered component: " << typeid(ComponentType)
                //     .name() << std::
                //     endl;
                //
                //     // Call your function with the correctly deduced type.
                //     // Ensure `js_context` and `ecs_registry` are accessible here.
                //     // CreateBuffer<ComponentType>(js_context, ecs_registry);
                //     });
            }
        },
        {
            Wudgine::Stages::ComponentRegistration, []() {
                // Здесь будет логика регистрации компонентов


                // ECS::ComponentHandler<Gameplay::Position>::RegisterMeta();
                // ECS::ComponentHandler<Gameplay::Rotation>::RegisterMeta();
                // ECS::ComponentHandler<Gameplay::Name>::RegisterMeta();
            }
        }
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
