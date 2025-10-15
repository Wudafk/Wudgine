#pragma once

#include "../Entity/EntityIteratorResolver.hpp"
#include <entt/entt.hpp>
#include <tuple>
#include <utility>
#include <functional>
#include "../Entity/EntityQueryMethodSignatureValidator.hpp"

namespace ECS {
    template<typename TSystem, typename = void>
    struct SystemUpdateMethodResolver {
        static_assert(std::is_class_v<TSystem>, "TSystem must be a class type.");
        static_assert(false, "System must have a valid Update method signature for ECS iteration.");
    };

    template<typename TSystem>
    struct SystemUpdateMethodResolver<TSystem, std::void_t<decltype(&TSystem::Update)> > {
        using SystemFilter = typename TSystem::FilterType;
        using FilterArgs = typename SystemFilter::args;
        using ResolvedTypes = QueryTypeResolver<FilterArgs>;

        using WithType = typename ResolvedTypes::With;
        using ExcludeType = typename ResolvedTypes::Exclude;
        using AnyType = typename ResolvedTypes::Any;
        using TagType = typename ResolvedTypes::Tag;
        using SharedType = typename ResolvedTypes::Shared;

        using UpdateMethod = decltype(&TSystem::Update);
        using ReturnTypeNew = std::function<void(iBaseSystem *, entt::registry &, double, const SystemState &)>;

        template<typename T>
        struct MethodTraits;

        template<typename ClassType, typename Return, typename... Args>
        struct MethodTraits<Return(ClassType::*)(Args...)> {
            using ArgsTuple = std::tuple<Args...>;
            static constexpr size_t ArgCount = sizeof...(Args);
        };

        using UpdateArgs = typename MethodTraits<UpdateMethod>::ArgsTuple;

        // Validation helper with the necessary template parameters
        template<typename ActualTuple, typename ExpectedTuple>
        struct SignatureMismatch {
            static_assert(
                std::is_same_v<ActualTuple, ExpectedTuple>,
                "The actual Update method signature does not match the expected signature from the FilterQuery."
            );
        };

        static void validateSignature() {
            using Validator = EntityQueryMethodSignatureValidator<UpdateArgs, FilterArgs>;
            if constexpr (!Validator::value) {
                using ExpectedFullSignature = typename ExpectedSignatureBuilder<UpdateArgs,
                    FilterArgs>::ExpectedFullTuple;
                SignatureMismatch<UpdateArgs, ExpectedFullSignature> error_helper{};
            }
        }

        // Метод возвращает лямбда-выражение общего типа.
        static ReturnTypeNew ResolveAndCreateWrapper() {
            validateSignature();

            auto wrapper = [](iBaseSystem *p_system_instance_void, entt::registry &p_registry, double dt,
                              const SystemState &systemState) {
                // Приведение void* к TSystem*, чтобы получить доступ к методу Update.
                TSystem *p_system_instance = static_cast<TSystem *>(p_system_instance_void);
                // auto constexpr len = MethodTraits<UpdateMethod>::ArgCount;
        // DEBUG::Log("[CHECK]: p_system_instance.name = " + p_system_instance->getName() + "; MethodTraits<UpdateMethod>::ArgCount = " + std::to_string(MethodTraits<UpdateMethod>::ArgCount));

                if constexpr (MethodTraits<UpdateMethod>::ArgCount == 0) {
                    (p_system_instance->*&TSystem::Update)();
                } else if constexpr (MethodTraits<UpdateMethod>::ArgCount == 1) {
                    (p_system_instance->*&TSystem::Update)(dt);
                } else if constexpr (MethodTraits<UpdateMethod>::ArgCount == 2) {
                    (p_system_instance->*&TSystem::Update)(dt, systemState);
                } else {
        // DEBUG::Log("[CHECK]: 2 p_system_instance.name = " + p_system_instance->getName() + "; MethodTraits<UpdateMethod>::ArgCount = " + std::to_string(MethodTraits<UpdateMethod>::ArgCount));

                    // Передаем все аргументы: dt, systemState, и затем компоненты
                    auto func_lambda2 = [p_system_instance, dt, &systemState](auto &&... args) {
        // DEBUG::Log("[CHECK]: 4 p_system_instance.name = " + p_system_instance->getName() + "; MethodTraits<UpdateMethod>::ArgCount = " + std::to_string(MethodTraits<UpdateMethod>::ArgCount));

                        (p_system_instance->*&TSystem::Update)(dt, systemState, std::forward<decltype(args)>(args)...);
                    };

        // DEBUG::Log("[CHECK]: 3 p_system_instance.name = " + p_system_instance->getName() + "; MethodTraits<UpdateMethod>::ArgCount = " + std::to_string(MethodTraits<UpdateMethod>::ArgCount));

                    EntityIteratorResolver<
                        WithType,
                        ExcludeType,
                        AnyType,
                        TagType,
                        SharedType
                    >::template Resolve<decltype(func_lambda2)>(&p_registry,
                                                                std::forward<decltype(func_lambda2)>(func_lambda2));
                }
            };
            return wrapper;
        }
    };
}
