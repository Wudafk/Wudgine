#pragma once

namespace Wudgine::Asset {
    class iShaderModule {
    public:
        virtual ~iShaderModule() = default;

        virtual void* GetNativeHandle() const = 0;
    };
}