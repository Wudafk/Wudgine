#include "include/api/PlatformBuildPipeline.hpp"


namespace fs = std::filesystem;



// Утилита для получения команды wpg с полным путем
std::string getWpgCommand() {
    // Формируем полный путь: WPB_ROOT_PATH / wpg
    return (WPB_ROOT_PATH / "wpg").string();
}

// Утилита для получения команды wpg с полным путем
std::string getWpmCommand() {
    // Формируем полный путь: WPB_ROOT_PATH / wpg
    return (WPB_ROOT_PATH / "wpm").string();
}