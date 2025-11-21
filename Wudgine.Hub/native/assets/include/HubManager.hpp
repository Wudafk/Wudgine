// include/HubManager.hpp
#pragma once

#include "DataTypes.hpp"
#include <vector>

// Класс-утилита для управления состоянием Wudgine Hub
class HubManager {
public:
    // Сканирует директорию с редакторами и возвращает список установленных версий
    static std::vector<EditorVersion> findInstalledEditors();

    // Читает JSON-файл и возвращает список отслеживаемых проектов
    static std::vector<ProjectInfo> findTrackedProjects();

    // Сохраняет обновленный список проектов в JSON-файл
    static void saveTrackedProjects(const std::vector<ProjectInfo>& projects);

private:
    // Глобальные пути теперь инкапсулированы здесь
    static const fs::path HUB_ROOT_DIR;
    static const fs::path EDITORS_DIR;
    static const fs::path PROJECTS_FILE;
};