#pragma once

#include "../../../packages/Wudgine.Hub.CLI.API/include/Wudgine.Hub.CLI.API/Pathes.hpp"

// Абстрактный базовый класс для одного шага в процессе создания проекта.
class ProjectCreationPipeline {
public:
    virtual ~ProjectCreationPipeline() = default; // Виртуальный деструктор обязателен

    // Возвращает имя пайплайна для вывода в лог.
    virtual std::string getName() const = 0;

    // Выполняет логику создания части проекта. Возвращает true в случае успеха.
    virtual bool execute(const PipelineContext& context) const = 0;
};