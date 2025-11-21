#pragma once

#include <fstream>

#include "../CreationPipeline/ProjectCreationPipeline.hpp"

// Пайплайн для создания Frontend части проекта
class FrontendProjectCreationPipeline : public ProjectCreationPipeline {
public:
    std::string getName() const override {
        return "Frontend Project Creation";
    }

    bool execute(const PipelineContext& context) const override {
        std::cout << "\n--- Running Pipeline: " << getName() << " ---" << std::endl;

        fs::path frontendPath = context.rootPath / "frontend";

        try {
            std::cout << "-> Creating 'frontend' directory at: " << frontendPath.string() << std::endl;
            fs::create_directory(frontendPath);

            // Создаем простой placeholder файл
            std::ofstream placeholder(frontendPath / "README.md");
            placeholder << "# Frontend Project\n\n";
            placeholder << "Place your frontend source code here (e.g., React, Vue, Svelte).\n";

        } catch (const fs::filesystem_error& e) {
            std::cerr << "❌ Failed to create frontend directory: " << e.what() << std::endl;
            return false;
        }

        return true;
    }
};