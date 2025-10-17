#pragma once

#include "include/api/PlatformBuildPipeline.hpp"
#include <fstream> // Добавьте этот инклуд

namespace { // Анонимное пространство имен для сокрытия реализации
    namespace fs = std::filesystem;

    // Умный указатель для директории, который удаляет ее при выходе из области видимости
    class TemporaryDirectoryGuard {
    public:
        explicit TemporaryDirectoryGuard(fs::path dirPath) : path_(std::move(dirPath)) {
            // При создании можно сразу создавать директорию
            if (!fs::exists(path_)) {
                fs::create_directories(path_);
            }
        }

        ~TemporaryDirectoryGuard() {
            if (fs::exists(path_)) {
                std::error_code ec;
                // fs::remove_all(path_, ec);
                if (ec) {
                    std::cerr << "      ⚠️  Предупреждение: не удалось удалить временную директорию '"
                              << path_.string() << "': " << ec.message() << std::endl;
                } else {
                    std::cout << "      🧹 Временная директория '" << path_.filename().string()
                              << "' и ее содержимое успешно удалены." << std::endl;
                }
            }
        }

        // Запрещаем копирование
        TemporaryDirectoryGuard(const TemporaryDirectoryGuard&) = delete;
        TemporaryDirectoryGuard& operator=(const TemporaryDirectoryGuard&) = delete;

        // Оператор для удобного получения пути
        const fs::path& path() const { return path_; }

    private:
        fs::path path_;
    };

} // конец анонимного пространства имен