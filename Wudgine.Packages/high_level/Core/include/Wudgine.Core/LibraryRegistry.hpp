#pragma once

#include <functional>
#include <vector>
#include <map>
#include "StageName.hpp"

namespace Wudgine {

    // void RegisterLibraryModule(RegistrationFunc reg, UnregistrationFunc unreg) {
    //     s_registrationFunctions.push_back(reg);
    //     s_unregistrationFunctions.push_back(unreg);
    // }
    using RegistrationFunc = std::function<void()>;
    using UnregistrationFunc = std::function<void()>;
    using StageMap = std::map<StageName, RegistrationFunc>;

    // Структура для передачи колбэков
    struct LibraryCallbacks {
        StageMap stages;
        UnregistrationFunc unregister;
    };

    // // Forward declaration of the WudgineLibrary class
    // class LibraryModule;
    //
    // // A helper struct to hold the functions with clear names
    // struct LibraryFunctions {
    //     RegistrationFunc Register;
    //     UnregistrationFunc Unregister;
    //
    //     // Make the WudgineLibrary class a friend so it can access the private members
    //     friend LibraryModule;
    // };
}
