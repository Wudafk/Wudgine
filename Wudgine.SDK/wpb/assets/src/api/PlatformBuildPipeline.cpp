#include "include/api/PlatformBuildPipeline.hpp"


namespace fs = std::filesystem;

bool PlatformBuildPipeline::generateTemporaryFiles(const fs::path& projectPath, const fs::path& tempDir) {
    // Базовая реализация ничего не делает, так как не все платформы
    // требуют генерации временных файлов.
    return true;
}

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