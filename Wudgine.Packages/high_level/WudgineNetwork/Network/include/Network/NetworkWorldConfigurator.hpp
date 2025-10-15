#pragma once

#include <memory>   // Для std::unique_ptr (удобно для управления памятью)
#include <map>
#include <string>
#include <vector>
#include <functional>
#include <sstream>   // For std::ostringstream
#include <iostream>  // For std::cerr
#include <cstdlib>   // For std::free (used with unique_ptr)

#include <cxxabi.h> // Для abi::__cxa_demangle
#include <execinfo.h> // For backtrace, backtrace_symbols
#include <dlfcn.h>   // For Dl_info (optional, but can provide more info)

#include "ServerConfig.hpp"
#include "../../../../ECS/include/ECS/World/WorldFactory.hpp"
#include "Debug/Debug.hpp"

#include "Network/api/iNetworkComponentSerializer.hpp"
#include "Network/NetworkTypes.hpp"
#include "Network/NetworkComponentTypeRegistry.hpp"
#include "Network/components/NetworkReplicatedComponent.hpp"
#include "Network/ENetServerNetworkInterface.hpp"

using namespace ECS;

namespace Network {

    class NetworkWorldConfigurator {
    private:
    public:
        // CONSTRUCTOR_ARGS_NEW(Network::NetworkWorldConfigurator);
        NetworkWorldConfigurator();

        //Core::WorldConfiguration loadWorldConfiguration(const std::string& configName) const override;
        void Setup(World& world);
    protected:
        // Переопределяем addSystems: здесь будем создавать системы и внедрять зависимости

    public:
        // Метод для регистрации функций-создателей сетевых сериализаторов (публичный для инициализации)

        template <typename T>
        void registerNetworkComponentSerializerCreator(std::function<std::unique_ptr<iNetworkComponentSerializer>()> creator_func) {
            // Внутри шаблонного метода мы получаем type_index из T
            // и вызываем нешаблонную версию.
            _registerNetworkComponentSerializerCreator(std::type_index(typeid(T)), std::move(creator_func));
        }

        void _registerNetworkComponentSerializerCreator(std::type_index typeIndex, std::function<std::unique_ptr<iNetworkComponentSerializer>()> creator_func) {
            if (networkComponentSerializerCreators.count(typeIndex)) {
                // Изменено на деманглированное имя:
                int status;
                // unique_ptr автоматически освободит память, выделенную abi::__cxa_demangle
                std::unique_ptr<char, decltype(&std::free)> demangledName(
                    abi::__cxa_demangle(typeIndex.name(), nullptr, nullptr, &status),
                    &std::free
                );
                DEBUG::Warning(std::string("WARNING (NetworkWorldFactory): Network component serializer creator for type_index ") + ((status == 0 ? demangledName.get() : typeIndex.name())) + " already registered. Overwriting.");
            }
            networkComponentSerializerCreators[typeIndex] = std::move(creator_func);
        }

    private:
        std::map<std::string, std::vector<ComponentConfig>> mockMultiplayerComponents;
        std::map<std::string, std::vector<SystemConfig>> mockMultiplayerSystems;

        // Хранилище создателей для сетевых сериализаторов
        std::unordered_map<std::type_index, std::function<std::unique_ptr<iNetworkComponentSerializer>()>> networkComponentSerializerCreators;
        // Хранилище для уже инстанцированных сетевых сериализаторов, принадлежащих фабрике
        mutable std::unordered_map<std::type_index, std::unique_ptr<iNetworkComponentSerializer>> instantiatedNetworkSerializers;

        // --- ИЗМЕНЕНО: Метод получения сериализатора теперь по type_index ---
        iNetworkComponentSerializer* getNetworkComponentSerializer(std::type_index typeIndex) const;
    };

}

