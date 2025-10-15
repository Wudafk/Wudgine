#pragma once

#include <vulkan/vulkan.h>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <any>

// Описание ресурса, как его видит пользователь
struct RGResourceHandle {
    std::string name;
};

// Внутреннее представление физического ресурса Vulkan
struct RGPhysicalResource {
    VkImage image = VK_NULL_HANDLE;
    VkImageView imageView = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    // ... также для буферов VkBuffer
};

// "Черная доска" для глобальных данных, доступных всем проходам
class RenderGraphBlackboard {
public:
    template<typename T>
    void Set(const std::string& key, const T& value) { data[key] = value; }

    template<typename T>
    const T& Get(const std::string& key) const { return std::any_cast<const T&>(data.at(key)); }
private:
    std::map<std::string, std::any> data;
};

// Контекст, передаваемый в лямбду выполнения прохода
class PassContext {
public:
    // Конструктор доступен только RenderGraph'у
    PassContext(VkCommandBuffer cmd, RenderGraphBlackboard& blackboard, std::map<std::string, RGPhysicalResource>& resources)
        : m_cmd(cmd), m_blackboard(blackboard), m_physicalResources(resources) {}

    VkCommandBuffer GetCommandBuffer() { return m_cmd; }

    template<typename T>
    const T& GetGlobalData(const std::string& key) const { return m_blackboard.Get<T>(key); }

    VkImageView GetImageView(const std::string& name) const {
        return m_physicalResources.at(name).imageView;
    }

    // ... высокоуровневые обертки
    // void DrawMeshList(...);

private:
    VkCommandBuffer m_cmd;
    RenderGraphBlackboard& m_blackboard;
    std::map<std::string, RGPhysicalResource>& m_physicalResources;
};