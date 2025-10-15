#pragma once
#include <map>
#include "RenderGraphTypes.hpp"

class GraphPassBuilder {
public:
    // ДОПОЛНЕНО: Структура для хранения информации о создаваемом ресурсе
    struct CreatedResourceInfo {
        std::string name;
        VkFormat format;
        // ... можно добавить размеры, сэмплирование и т.д.
    };

    GraphPassBuilder(const std::string& name) : m_passName(name) {}

    // Декларация выходов
    RGResourceHandle CreateTexture(const std::string& name, VkFormat format) {
        // Записываем имя в список выходов
        m_writes.push_back(name);
        // Сохраняем метаданные для фазы создания ресурсов
        m_createdResourceInfo[name] = { name, format };
        return { name };
    }

    RGResourceHandle WritesToSwapchain() {
        m_writes.push_back("swapchain_image");
        return { "swapchain_image" };
    }

    // Декларация входов
    GraphPassBuilder& ReadsTexture(const std::string& name) {
        m_reads.push_back(name);
        return *this;
    }

    // Установка логики выполнения
    using ExecuteFunc = std::function<void(PassContext&)>;
    void SetExecuteCallback(ExecuteFunc&& func) {
        m_executeCallback = std::move(func);
    }

    // Геттеры для доступа из RenderGraph
    const std::string& GetName() const { return m_passName; }
    const std::vector<std::string>& GetReads() const { return m_reads; }
    const std::vector<std::string>& GetWrites() const { return m_writes; }
    const ExecuteFunc& GetCallback() const { return m_executeCallback; }
    const std::map<std::string, CreatedResourceInfo>& GetCreatedResourceInfo() const { return m_createdResourceInfo; }

private:
    std::string m_passName;
    std::vector<std::string> m_reads;
    std::vector<std::string> m_writes;
    ExecuteFunc m_executeCallback;
    // ДОПОЛНЕНО: Хранилище метаданных
    std::map<std::string, CreatedResourceInfo> m_createdResourceInfo;
};
