// network/GameplayModuleInitializer.hpp

#ifndef NETWORKMODULEINITIALIZER_H
#define NETWORKMODULEINITIALIZER_H

#include "NetworkComponentTypeRegistry.hpp"
#include "NetworkWorldConfigurator.hpp"
#include "api/iServerNetworkInterface.hpp"

// Возможно, это будет класс или структура, которая содержит методы инициализации
// или какие-то общие объявления для вашего модуля.
namespace Network {

    class NetworkModuleInitializer {
    public:
        static void Initialize(Core::World& world, Network::NetworkWorldConfigurator& factory, Network::NetworkComponentTypeRegistry& typeRegistry, Network::iServerNetworkInterface& networkInterface);
        // Добавьте другие члены, если они нужны для вашего модуля
    };

} // namespace Network

#endif // NETWORKMODULEINITIALIZER_H