#pragma once
#include "include/api/PlatformBuildPipeline.hpp"

/**
 * @brief Пайплайн для сборки под Windows (кросс-компиляция с macOS).
 */
class WindowsBuildPipeline : public PlatformBuildPipeline {
public:
    using PlatformBuildPipeline::PlatformBuildPipeline;

private:
    fs::path writeWindowsToolchainFile(const fs::path& buildDir);

    bool runProjectGeneration() override;
    bool runCMakeAndCompile() override;
    bool cookAssets() override;
    bool packageDependencies() override;
    bool createDistributionPackage() override;
};