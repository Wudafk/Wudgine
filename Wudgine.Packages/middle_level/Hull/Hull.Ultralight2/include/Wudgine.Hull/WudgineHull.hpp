#pragma once

#include <functional>
#include <ECS/Entity/Entity.hpp>

#include "Wudgine.Shell/WudgineShellContext.hpp"

namespace Wudgine::Hull {

class WudgineHull : public Wudgine::Shell::WudgineShellContext  {
    public:
        WudgineHull();

        ~WudgineHull() = default;

        void RenderProcessUpdate() override {
//            CefDoMessageLoopWork();
        }

        static int Run(const std::function<void(ECS::Entity)>& onRun);
    };
}
