#pragma once
#include "include/api/PlatformBuildPipeline.hpp"

/**
 * @brief Пайплайн для сборки под Linux.
 */
class LinuxBuildPipeline : public PlatformBuildPipeline {
public:
    using PlatformBuildPipeline::PlatformBuildPipeline;


    bool runProjectInstallDependencies() override;
private:
    bool runProjectGeneration() override;
    bool runCMakeAndCompile() override;
    bool cookAssets() override;
    bool packageDependencies() override;
    bool createDistributionPackage() override;
    bool copyRequiredDependencies() override;
};