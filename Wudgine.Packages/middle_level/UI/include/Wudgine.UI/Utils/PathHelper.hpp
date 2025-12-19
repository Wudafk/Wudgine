#pragma once

#include <string>
#include <filesystem>
#include "Utils/PathHelper.hpp"

namespace Wudgine::UI::Utils {

    class PathHelper {
    public:
        static std::string DetermineStartUrl() {
            namespace fs = std::filesystem;
            std::string exePathStr = Wudgine::Utils::PathHelper::GetExecutablePath();
            if (exePathStr.empty()) return "http://localhost:3000";

            fs::path exePath = fs::path(exePathStr);
            fs::path resourcePath;
            bool isBundle = false;

            #ifdef __APPLE__
            if (exePathStr.find(".app/Contents/MacOS/") != std::string::npos) {
                isBundle = true;
                // Go up 3 levels: Exe -> MacOS -> Contents -> App.app
                fs::path bundleRoot = exePath.parent_path().parent_path().parent_path();
                resourcePath = bundleRoot / "Contents" / "resources" / "frontend" / "public" / "index.html";
            }
            #endif

            if (!isBundle) {
                resourcePath = exePath.parent_path() / "index.html";
            }

            if (fs::exists(resourcePath)) {
                return "file://" + resourcePath.string();
            }
            return "http://localhost:3000";
        }
    };
}