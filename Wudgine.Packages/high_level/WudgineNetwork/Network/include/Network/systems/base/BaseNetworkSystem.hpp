#pragma once

#include <entt/entt.hpp>

#include "Network/api/iNetworkComponentSerializer.hpp" // Включаем, так как система будет использовать этот интерфейс
#include "Network/components/NetworkReplicatedComponent.hpp" // <--- НОВОЕ: Для NetworkReplicated
#include "Network/NetworkComponentTypeRegistry.hpp"
#include "Network/api/iServerNetworkInterface.hpp"
#include "Network/ENetServerNetworkInterface.hpp"

#include <utility>
#include <vector> // Для вектора сериализаторов
#include <map>    // Для удобства доступа к сериализаторам по имени

#include "ECS/System/iSystem.hpp"
#include "Debug/Debug.hpp"

using namespace ECS;

namespace Network {
    class iNetworkComponentSerializer;
    class NetworkComponentTypeRegistry;
    class iServerNetworkInterface;

    class BaseNetworkSystem {
    public:
        // Конструктор теперь принимает только нужные зависимости
        BaseNetworkSystem(std::shared_ptr<NetworkComponentTypeRegistry> typeRegistry, std::shared_ptr<iServerNetworkInterface> networkInterface)
        : _typeRegistry(std::move(typeRegistry)),
        _networkInterface(std::move(networkInterface)) {}

        virtual ~BaseNetworkSystem() = default;

        void Update(double deltaTime);

    protected:
        std::shared_ptr<NetworkComponentTypeRegistry> _typeRegistry;
        std::shared_ptr<iServerNetworkInterface> _networkInterface;

        // !!! Геттер, который возвращает ссылку !!!
        iServerNetworkInterface& getNetworkInterface() const {
            if (!_networkInterface) {
                // Если указатель нулевой, лучше выбросить исключение,
                // чтобы избежать segfault
                DEBUG::Error("Network interface is not set.");
            }
            return *_networkInterface;
        }
        // Хранилище сериализаторов, которые были внедрены в систему
        //std::map<std::string, iNetworkComponentSerializer*> componentSerializers;

        // Вспомогательный метод для получения сериализатора по имени
        iNetworkComponentSerializer* getSerializer(const std::string& name) const;
    };

} // namespace MyGame