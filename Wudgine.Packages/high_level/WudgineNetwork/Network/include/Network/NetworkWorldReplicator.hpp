#pragma once

#include <vector>
#include <map>         // Still using map, but now with type_index as key
#include <string>      // Potentially still for debug/error messages
#include <memory>
#include <typeindex>   // For std::type_index

#include "../../../../ECS/include/ECS/World/World.hpp"

#include "Network/api/iNetworkComponentSerializer.hpp"
#include "Network/NetworkTypes.hpp"
#include "Network/NetworkComponentTypeRegistry.hpp" // Make sure this is the correct path to your registry
#include "Network/components/NetworkReplicatedComponent.hpp" // For NetworkReplicated

using namespace ECS;

namespace Network {

    // Forward declarations
    class NetworkSendSystem;
    class NetworkReceiveSystem;

    class NetworkWorldReplicator {
    public:
        // Replicator now takes NetworkComponentTypeRegistry to get component IDs
        NetworkWorldReplicator(
            World& world,
            const NetworkComponentTypeRegistry& typeRegistry, // NEW: Pass the type registry
            const std::vector<Network::iNetworkComponentSerializer*>& serializers);
        CONSTRUCTOR_ARGS_NEW(Network::NetworkWorldReplicator, World&, const Network::NetworkComponentTypeRegistry&, const std::vector<Network::iNetworkComponentSerializer*>&);

        Network::WorldNetworkPacket getReplicatedWorldState() const;

    private:
        World& m_world; // Not owned
        const NetworkComponentTypeRegistry& m_typeRegistry; // Reference to the shared type registry (not owned)
        // Map serializers by their std::type_index for efficient lookup
        std::unordered_map<std::type_index, Network::iNetworkComponentSerializer*> m_componentSerializers; // Change map key

        // Helper to get serializer by type_index
        Network::iNetworkComponentSerializer* getSerializer(std::type_index typeIndex) const;
    };

}
