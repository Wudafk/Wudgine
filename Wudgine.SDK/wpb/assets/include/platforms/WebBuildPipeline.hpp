#pragma once
#include "include/api/PlatformBuildPipeline.hpp"

/**
 * @brief Пайплайн для сборки под Браузер (WebGPU/WASM) через Emscripten.
 */
class WebBuildPipeline : public PlatformBuildPipeline { // <-- НОВЫЙ КЛАСС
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