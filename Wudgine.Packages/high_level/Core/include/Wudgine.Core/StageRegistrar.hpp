#pragma once

#include <functional>
#include <vector>
#include <map>
#include <iostream>

#include "StageName.hpp"

namespace Wudgine {
    using StageCallback = std::function<void()>;

    inline std::map<StageName, std::vector<StageCallback> > s_stageRegistry;

    static void RegisterForStage(const StageName &stage, StageCallback callback) {
        s_stageRegistry[stage].push_back(callback);
    }

    static void RunStage(const StageName &stage) {
        auto casd = s_stageRegistry.count(stage);

        if (casd) {
            for (const auto &callback: s_stageRegistry.at(stage)) {
std::cout << "4 in JSBridge Registered component : stage =" << stage << std::endl;

                callback();
            }
        }
    }

    // A class to automate stage-based registration on startup.
    class StageRegistrar {
    public:
        static void OnStage(const StageName &stage, StageCallback func) {
            RegisterForStage(stage, func);
        }
    };

    // StageRegistrar::OnStage(Wudgine::Stages::ComponentRegistration, []() {
    // });
}
