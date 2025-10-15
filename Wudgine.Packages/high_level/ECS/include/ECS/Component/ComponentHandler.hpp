#pragma once

#include <vector>

#include "ComponentMetadata.hpp"

namespace ECS {

    // Проверка наличия специализации
    template<typename TComponentMetadata, typename = void>
    struct has_metadata_specialization : std::false_type {};

    template<typename TComponentMetadata>
    struct has_metadata_specialization<TComponentMetadata, std::void_t<decltype(&TComponentMetadata::Registrar::Register)>> : std::true_type {};

    // template<typename T>
    // concept HasMetadataSpecialization = requires {
    //     ComponentMetadata<T>::RegisterMeta();
    // };
    //
    // template<typename T>
    // void EnforceMetadataSpecialization() {
    //     static_assert(HasMetadataSpecialization<T>, "Missing ComponentMetadata specialization");
    // }

    template<typename TComponentMetadata>
    struct ComponentHandler {
        static void RegisterMeta() {
            // Call the enforcer before doing any work
            // ECS::EnforceMetadataSpecialization<T>();

            // // Now, call the actual metadata registration
            // ComponentMetadata<T>::RegisterMeta();
            if constexpr (has_metadata_specialization<TComponentMetadata>::value) {
                TComponentMetadata::Registrar::Register();
            } else {
                static_assert(has_metadata_specialization<TComponentMetadata>::value,
                    "Error: Missing ComponentMetadata specialization for this component.");
            }
        }
    };
}
