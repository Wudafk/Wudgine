#pragma once

#include <string>
#include <filesystem>

#ifdef _WIN32
#include <windows.h>
#elif __linux__
#include <unistd.h>
#include <limits.h>
#elif __APPLE__
#include <mach-o/dyld.h>
#endif

namespace Wudgine::Utils {

    class PathHelper {
    public:
        static std::string GetExecutablePath() {
            #ifdef _WIN32
                char buffer[1024];
                GetModuleFileName(NULL, buffer, sizeof(buffer));
                return std::string(buffer);
            #elif __linux__
                char buffer[PATH_MAX];
                ssize_t len = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
                if (len != -1) { buffer[len] = '\0'; return std::string(buffer); }
                return "";
            #elif __APPLE__
                char buffer[1024];
                uint32_t size = sizeof(buffer);
                if (_NSGetExecutablePath(buffer, &size) == 0) return std::string(buffer);
                return "";
            #else
                return "";
            #endif
        }

        static std::string DetermineStartUrl() {
            namespace fs = std::filesystem;
            std::string exePathStr = GetExecutablePath();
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