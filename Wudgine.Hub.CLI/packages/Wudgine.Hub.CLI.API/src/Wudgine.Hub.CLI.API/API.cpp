#include "Wudgine.Hub.CLI.API/API.hpp"

#include <iostream>
#include <vector>

using namespace Wudgine::Hub::CLI;

/**
 * @brief Проверяет наличие файла-маркера .install_success внутри папки редактора.
 * @param editorPath Полный путь к папке редактора.
 * @return true, если маркер найден.
 */
bool API::_isEditorInstalled(const fs::path& editorPath) {
    fs::path markerPath = editorPath / ".install_success";
    return fs::exists(markerPath);
}

std::vector<std::string> API::GetEditorList() {
    std::cout << "CreateProject... " << std::endl;
    std::cout << "with editor version path: " << EDITORS_DIR << std::endl;
    fs::path editorsPath = EDITORS_DIR;
    std::vector<std::string> editorsList;

    try {
        // Проверяем, существует ли указанная директория
        if (fs::exists(editorsPath) && fs::is_directory(editorsPath)) {
            // Итерируемся по всем элементам внутри директории
            for (const auto& entry : fs::directory_iterator(editorsPath)) {
                // Проверяем, является ли текущий элемент директорией (папкой)
                if (entry.is_directory()) {
                    // Добавляем имя папки в список
                    // entry.path().filename() возвращает только имя файла/папки,
                    // а .string() преобразует его в std::string.
                    if (_isEditorInstalled(entry.path())) {
                        // Добавляем имя папки в список
                        editorsList.push_back(entry.path().filename().string());
                    } else {
                        // Опционально: лог для отладки
                        // std::cout << "Пропущена папка (нет маркера успеха): " << entry.path().filename().string() << std::endl;
                    }
                }
            }
        } else {
            std::cerr << "Ошибка: Директория не существует или это не директория: " << editorsPath << std::endl;
        }
    } catch (const fs::filesystem_error& e) {
        std::cerr << "Ошибка файловой системы: " << e.what() << std::endl;
    }

    return editorsList;
}

void API::CreateProject() {
    std::cout << "CreateProject... " << std::endl;
    std::cout << "with editor version path: " << EDITORS_DIR << std::endl;
    auto editorList = Wudgine::Hub::CLI::API::GetEditorList();
    std::cout << "with editorsList[0]: " << editorList[0] << std::endl;
    std::cout << "with editorsList[1]: " << editorList[1] << std::endl;
}
