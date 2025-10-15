#include <iostream>


#include "Gameplay/components/Position.hpp" // Example component
#include "Gameplay/components/Name.hpp"     // Example component

#include "Network/api/iNetworkComponentSerializer.hpp"
#include "Network/NetworkTypes.hpp"
#include "Network/NetworkComponentTypeRegistry.hpp" // For NetworkComponentTypeRegistry
#include "Network/components/NetworkReplicatedComponent.hpp" // For NetworkReplicated
#include "Network/NetworkWorldReplicator.hpp"

namespace Network {

NetworkWorldReplicator::NetworkWorldReplicator(
    World& world,
    const NetworkComponentTypeRegistry& typeRegistry, // NEW PARAMETER
    const std::vector<Network::iNetworkComponentSerializer*>& serializers)
    : m_world(world),
      m_typeRegistry(typeRegistry) // Initialize the reference
{
    for (Network::iNetworkComponentSerializer* ser : serializers) {
        if (ser) {
            // Store serializer by its component's type_index
            m_componentSerializers[ser->getComponentTypeIndex()] = ser;
        }
    }
    std::cout << "NetworkWorldReplicator initialized with " << m_componentSerializers.size() << " serializers.\n";
}

// Changed to accept std::type_index
Network::iNetworkComponentSerializer* NetworkWorldReplicator::getSerializer(std::type_index typeIndex) const {
    auto it = m_componentSerializers.find(typeIndex);
    if (it != m_componentSerializers.end()) {
        return it->second;
    }
    // For error message, convert type_index back to name (less efficient, but only for errors)
    std::cerr << "ERROR (NetworkWorldReplicator): Serializer for component type '" << typeIndex.name() << "' not found.\n";
    return nullptr;
}

Network::WorldNetworkPacket NetworkWorldReplicator::getReplicatedWorldState() const {
    Network::WorldNetworkPacket packet;
    // Iterate over entities that should be replicated

    //TODO: вернуть здесь, заменив на новый способ перебора EntityView
    return packet;
//     auto view = ECS::CreateEntityQuery(*m_world.getEntityManager()->getRegistry()).With<Network::NetworkReplicatedComponent>().Build(); // Use the correct namespace for NetworkReplicatedComponent
//
//     for (auto [entity, replicated]: view) {
// //        std::cout << "Found an entity with X" << std::endl;
// //    }
// //    for (auto entity : view) {
//         // --- Serialize PositionComponent ---
//         if (m_world.getEntityManager()->hasComponent<Gameplay::Position>(entity)) {
//             Network::iNetworkComponentSerializer* serializer = getSerializer(std::type_index(typeid(Gameplay::Position)));
//             if (serializer) {
//                 // Call serializeComponent which now takes typeRegistry
//                 std::optional<NetworkComponentData> opt_comp_data = serializer->serializeComponent(
//                         *m_world.getEntityManager()->getRegistry(),
//                     entity,
//                     m_typeRegistry); // Pass the type registry
//
//                 if (opt_comp_data.has_value()) {
//                     NetworkComponentData comp_data = opt_comp_data.value();
//                     comp_data.entityId = entity; // Store entt::entity directly
//                     // comp_data.componentId is already set by the serializer
//                     // comp_data.is_removed is handled by serializer (should be false for updates)
//
//                     packet.componentUpdates.push_back(comp_data);
//                 }
//             }
//         }
//         // --- Serialize NameComponent ---
//         if (m_world.getEntityManager()->hasComponent<Gameplay::NameComponent>(entity)) {
//             Network::iNetworkComponentSerializer* serializer = getSerializer(std::type_index(typeid(Gameplay::NameComponent)));
//             if (serializer) {
//                 // Call serializeComponent which now takes typeRegistry
//                 std::optional<NetworkComponentData> opt_comp_data = serializer->serializeComponent(
//                         *m_world.getEntityManager()->getRegistry(),
//                     entity,
//                     m_typeRegistry); // Pass the type registry
//
//                 if (opt_comp_data.has_value()) {
//                     NetworkComponentData comp_data = opt_comp_data.value();
//                     comp_data.entityId = entity; // Store entt::entity directly
//                     // comp_data.componentId is already set by the serializer
//                     // comp_data.is_removed is handled by serializer (should be false for updates)
//
//                     packet.componentUpdates.push_back(comp_data);
//                 }
//             }
//         }
//         // ... add other components that need to be replicated based on their type_index
//         // This manual listing can be optimized later (see below)
//     }
//     std::cout << "NetworkWorldReplicator: Generated world state with " << packet.componentUpdates.size() << " component updates.\n";
//     return packet;
}

}
