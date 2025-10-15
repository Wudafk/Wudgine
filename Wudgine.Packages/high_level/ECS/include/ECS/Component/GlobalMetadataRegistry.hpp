#pragma once

#include <map>
#include <vector>
#include <typeindex>

#include "ECS/components/Parent.hpp"

namespace ECS {
    struct ComponentMetadataInfo {
        std::vector<size_t> offsets;
        // You can add more metadata here, like field names, etc.
    };

    // A global registry to store metadata for all components.
    // This is the single source of truth for all component metadata.
    inline std::map<std::type_index, ComponentMetadataInfo> g_componentMetadataOffsetsRegistry;

    class GlobalMetadataRegistry {
    public:
        template<typename T, size_t N>
        void RegisterMetadataOffsets(const std::array<size_t, N>& offsets) {
            g_componentMetadataOffsetsRegistry[typeid(T)] = {
                std::vector<size_t>(offsets.begin(), offsets.end())
            };
        }

        template<typename T>
        static std::vector<size_t> GetMetadataOffsets() {
            return g_componentMetadataOffsetsRegistry[typeid(T)].offsets;
        }
    };

    // void QWE() {
    //     RegisterMetadata<ECS::Parent>({
    //             offsetof(Parent, size),
    //             offsetof(Parent, position)
    //         });
    // }
}

// ECS::RegisterMetadata<ECS::Parent>({
//                 offsetof(ECS::Parent, size),
//                 offsetof(ECS::Parent, position)
//             });
//
//
// struct ComponentMetadata<ECS::Parent>({
//                 offsetof(ECS::Parent, size),
//                 offsetof(ECS::Parent, position)
//             });
