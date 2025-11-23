#pragma once
#include "include/api/PlatformBuildPipeline.hpp"

/**
 * @brief Пайплайн для сборки под macOS (нативная сборка).
 */
class MacOSBuildPipeline : public PlatformBuildPipeline {
public:
    using PlatformBuildPipeline::PlatformBuildPipeline;

private:
    bool runProjectGeneration() override;
    bool runCMakeAndCompile() override;
    bool cookAssets() override;
    bool packageDependencies() override;
    bool createDistributionPackage() override;

protected:
    bool generateTemporaryFiles(const fs::path& projectPath, const fs::path& tempDir) override;

};