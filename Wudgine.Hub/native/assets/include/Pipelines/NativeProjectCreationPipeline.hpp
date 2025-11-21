#pragma once

#include <iostream>

#include "../CreationPipeline/ProjectCreationPipeline.hpp"
#include "include/Commands.hpp"

// Пайплайн для создания C++/Native части проекта
class NativeProjectCreationPipeline : public ProjectCreationPipeline {
public:
    std::string getName() const override {
        return "Native Project Creation";
    }

    bool execute(const PipelineContext& context) const override {
        std::cout << "\n--- Running Pipeline: " << getName() << " ---" << std::endl;

        // Определяем пути к SDK
        fs::path sdkBinPath = context.editor.installPath / SDK_BIN_DIR_NAME;
        fs::path wpg_executable = sdkBinPath / "wpg";
        fs::path wpm_executable = sdkBinPath / "wpm";

        if (!fs::exists(wpg_executable) || !fs::exists(wpm_executable)) {
            std::cerr << "❌ CRITICAL: SDK tools (wpg, wpm) not found in " << sdkBinPath.string() << std::endl;
            return false;
        }

        // 1. Создание структуры нативного проекта с помощью wpg
        std::cout << "-> Generating native project structure..." << std::endl;
        std::string nativeProjectName = "native";
        fs::path nativeProjectPath = context.rootPath / nativeProjectName;

        // wpg создает проект "native" внутри корневой папки проекта
        std::string wpg_command = "\"" + wpg_executable.string() + "\" create \"" + nativeProjectName + "\" --path \"" + context.rootPath.string() + "\"";
        if (!Commands::executeCommand(wpg_command)) {
            std::cerr << "❌ Native project generation failed." << std::endl;
            return false;
        }

        // 2. Установка зависимостей для нативного проекта с помощью wpm
        std::cout << "-> Installing native dependencies..." << std::endl;
        std::string wpm_command = "\"" + wpm_executable.string() + "\" install";
        if (!Commands::executeCommand(wpm_command, nativeProjectPath)) {
            std::cerr << "❌ Native dependency installation failed." << std::endl;
            return false;
        }

        return true;
    }
};