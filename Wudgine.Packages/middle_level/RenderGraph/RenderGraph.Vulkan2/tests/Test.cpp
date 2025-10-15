#include "Wudgine.RenderGraph.Vulkan/RenderPipeline.hpp"
#include <vector>

// Заглушки для симуляции
struct Camera {
    glm::mat4 GetViewMatrix() const { return {}; }
    glm::mat4 GetProjectionMatrix() const { return {}; }
};

struct Scene {
    std::vector<Renderable> GetOpaqueObjects() const { return { {}, {} }; } // 2 объекта для примера
    int GetLightSources() const { return 1; } // 1 источник света
};


class Application {
public:
    void Run() {
        // --- Инициализация ---
        VkDevice dummyDevice = (VkDevice)0x1;
        VkCommandBuffer dummyCmd = (VkCommandBuffer)0x2;

        m_renderGraph = std::make_unique<VulkanRenderGraph>(dummyDevice);
        m_deferredPipeline = std::make_unique<DeferredRenderPipeline>();

        // --- Главный цикл (симулируем 2 кадра) ---
        for (int i = 0; i < 2; ++i) {
            std::cout << "\n================== FRAME " << i << " ==================\n";
            PrepareAndRenderFrame(dummyCmd);
        }
    }

private:
    void PrepareAndRenderFrame(VkCommandBuffer cmd) {
        // 1. Создаем "черную доску" с данными этого кадра
        RenderGraphBlackboard blackboard;
        blackboard.Set("MainViewMatrix", m_camera.GetViewMatrix());
        blackboard.Set("MainProjectionMatrix", m_camera.GetProjectionMatrix());
        blackboard.Set("OpaqueRenderables", m_scene.GetOpaqueObjects());
        blackboard.Set("LightData", m_scene.GetLightSources());

        // 2. Просто запускаем ВЕСЬ пайплайн одной командой
        // Он сам соберет граф, используя данные из blackboard,
        // и выполнит его через m_renderGraph
        m_deferredPipeline->Execute(*m_renderGraph, cmd, blackboard);
    }

    Camera m_camera;
    Scene m_scene;
    std::unique_ptr<VulkanRenderGraph> m_renderGraph;
    std::unique_ptr<DeferredRenderPipeline> m_deferredPipeline;
};


int main() {
    Application app;
    app.Run();
    return 0;
}