#pragma once

#include "LibraryRegistry.hpp"
#include "StageRegistrar.hpp"
#include <iostream>

namespace Wudgine {
    class LibraryModule {
    public:
        LibraryModule(LibraryCallbacks callbacks) {
std::cout << "pre 1 in JSBridge Registered component: " << std::endl;

            for (const auto& pair : callbacks.stages) {
std::cout << "pre 2 in JSBridge Registered component: " << std::endl;

                RegisterForStage(pair.first, pair.second);
std::cout << "pre 3 in JSBridge Registered component: " << std::endl;

            }
            // Также зарегистрировать Unregister, если необходимо для горячей перезагрузки
            // Например: RegisterUnregisterCallback(callbacks.unregister);
        }
    };
}
