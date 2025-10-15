#pragma once

#include "GlobalMetadataRegistry.hpp"
#include <typeindex>
#include <array>
#include "Utils/nameof.hpp"

#include "ComponentDispatcher.hpp"
#include <cstddef>

#include "Callback.hpp"

namespace ECS {
    //     template<typename T, size_t N>
    //     struct MetadataRegistrator {
    //         std::array<uint32_t, N> offsets;
    //
    //         // The constructor registers the metadata at startup.
    //         MetadataRegistrator(const std::array<uint32_t, N>& offsets_arr) : offsets(offsets_arr) {
    //             g_componentMetadataRegistry[typeid(T)] = {
    //                 std::vector<uint32_t>(offsets.begin(), offsets.end())
    //             };
    //         }
    //     };
    template<typename TComponent, auto TMember, typename Name>
    struct FieldMetadataRegistrar {
        FieldMetadataRegistrar(entt::meta_factory<TComponent> &factory) {
            // Здесь происходит сама регистрация поля
            factory.template data < TMember > (ECS::MetaPropertyNamesMap::Register(std::string(NAMEOF_MEMBER(TMember))));
        }
    };


    template<typename T, typename Member>
    constexpr std::size_t offset_of(Member T::*member) {
        return reinterpret_cast<std::size_t>(
            &(reinterpret_cast<T const volatile*>(0)->*member));
    }

    template<typename T, typename... Members>
    constexpr auto get_member_offsets(Members... members) {
        return std::array<std::size_t, sizeof...(Members)>{
            offset_of<T>(members)...
        };
    }

    template<typename ComponentType, typename CtorArgsList, auto... TMembers>
    struct ComponentMetadataRegistrar;

    template<typename ComponentType, typename... CtorArgs, auto... TMembers>
    struct ComponentMetadataRegistrar<ComponentType, entt::type_list<CtorArgs...>, TMembers...> {

        template<typename T, typename Member>
        constexpr std::size_t offset_of(Member T::*member) {
            return reinterpret_cast<std::size_t>(&(((T *) 0)->*member));
        }

        // struct Callback {
        //     template<typename T>
        //     void operator()() const {
        //         std::cout << "Callback: Registered component: " << typeid(T).name() << std::endl;
        //     }
        //
        //     // void Process(void* callback_ptr) {
        //     //         TCallback& callback = *static_cast<TCallback*>(callback_ptr);
        //     //         // Она вызывает шаблонный оператор на этом коллбэке,
        //     //         // передавая ему тип T.
        //     //         callback.operator()<T>();
        //     // }
        // };

        // struct Callback {
        //     template<typename Tag>
        //     void operator()(Tag) const {
        //         using ComponentType = typename Tag::type;
        //         std::cout << "Registered component: " << typeid(ComponentType).name() << std::endl;
        //     }
        // };

        static void Register() {
            std::cout << "-11 RunComponentRegistrationHandlerDeferredSubscriptions: = " <<
                    "" << std::endl;
            std::cout << "-11 RunComponentRegistrationHandlerDeferredSubscriptions: DispatcherMap::get().size() = " <<
                    DispatcherMap::get2().size() << std::endl;

            auto factory = entt::meta_factory<ComponentType>();

            std::string s = std::string(static_cast<std::string_view>(ComponentType::iComponentId::id));

            factory.type(entt::hashed_string(s.c_str()));

            factory.template ctor<CtorArgs...>();

            (FieldMetadataRegistrar<ComponentType, TMembers, decltype(NAMEOF_MEMBER(TMembers))>{factory}, ...);

            // // ✅ Fold expression вместо std::apply
            // (register_field(TMembers), ...);

            // std::apply([&](auto... member_ptrs) {
            //     (register_field(member_ptrs), ...);
            // }, TMembers...);
            //
            static const auto offsets = get_member_offsets<ComponentType>(TMembers...);

            // static constexpr auto offsets = get_member_offsets<ComponentType>(TMembers...);

            // static constexpr std::array<std::size_t, sizeof...(TMembers)> offsets = {
                // offsetof(ComponentType, TMembers)...
            // };


            //===

            // static constexpr std::array<std::size_t, sizeof...(TMembers)> offsets = {
            //     offsetof(ComponentType, TMembers)... // ❗ Это тоже нужно адаптировать
            // };

            GlobalMetadataRegistry registry;
            registry.RegisterMetadataOffsets<ComponentType, sizeof...(TMembers)>(offsets);

            // ECS::GlobalMetadataRegistry::RegisterMetadataOffsets<ComponentType>(offsets);



            std::cout << "1 check" << std::endl;
            // auto callback = [](auto component_type_tag) {
            //     // using ComponentType = decltype(component_type_tag)::id;
            //     std::cout << "QQWE EE  in JSBridge Registered component: " << typeid(ComponentType).name() << std::endl;
            // };

            registerDispatcher<ComponentType, Callback>();

            // ComponentSubscriberRegistry::notify<ComponentType>();

            std::cout << "1 check" << std::endl;
            // Now, you can use `decltype(callback)` as the second template argument.
        }
    };
}
