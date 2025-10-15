#pragma once

namespace Wudgine::Shell {

class WudgineShellContext {
public:
    virtual void RenderProcessUpdate() = 0;
};

}