#pragma once
#include "include/DataTypes.hpp"

namespace fs = std::filesystem;

// Контекст, передаваемый в каждый шаг пайплайна создания проекта.
struct PipelineContext {
    const fs::path& rootPath;           // Корневой путь всего проекта (e.g., /path/to/MyGame)
    const std::string& projectName;     // Имя всего проекта (e.g., "MyGame")
    const EditorVersion& editor;        // Выбранная версия редактора
};