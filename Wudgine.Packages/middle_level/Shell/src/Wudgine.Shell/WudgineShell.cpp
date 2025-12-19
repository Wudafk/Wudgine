#include "Wudgine.Shell/WudgineShell.hpp"

#include "Wudgine.Render.Vulkan/VulkanRenderer.hpp"
#include "Wudgine.Render.Vulkan/Texture/VulkanTextureManager.hpp"
#include "Wudgine.RenderGraph.Vulkan/VulkanRenderGraph.hpp"

#if BUILD_EDITOR
#include "Wudgine.Editor/WudgineEditor.hpp"
#else

#include <functional>

#endif

using namespace Wudgine::Shell;

// Конструктор
WudgineShell::WudgineShell(std::shared_ptr<WudgineShellContext> p_wudgineShellContext) : m_wudgineShellContext(p_wudgineShellContext) {
//    WudgineShell::WudgineShell() {
}

void WudgineShell::InitializeRuntime() {
    m_wudgineRuntime = std::make_shared<WudgineRuntime>(shared_from_this());
}


// Деструктор
WudgineShell::~WudgineShell() {
//        // Очистка ресурсов в правильном порядке
    m_wudgineRuntime.reset();
    m_renderGraph.reset();
    m_renderer.reset();
    m_diContainer.reset();
//    m_window.reset();
//        // m_window будет уничтожено автоматически
}

void *WudgineShell::InitializeAndGetNativeHandle(Wudgine::Shell::CreateNativeWindowFunction createWindow) {
    size_t width = 2500;
    size_t height = 1200;
// Создаем окно
    m_window = createWindow(width, height, "Wudgine Editor");
//
////        // Создаем рендерер и инициализируем его с хэндлом окна
////        m_vulkanRenderer = std::make_unique<VulkanRenderer>();
////        m_vulkanRenderer->Initialize(width, height, m_window->GetNativeHandle());
//

    m_diContainer = Wu::DI::DIContainer::Create();
    m_diContainer->Register<Wudgine::Asset::AssetRegistry>(Wudgine::Asset::AssetRegistry::GetShared());
    m_renderer = Wudgine::Render::Vulkan::VulkanRenderer::Create(m_diContainer, VulkanWindowParams{std::dynamic_pointer_cast<iVulkanWindow>(m_window), (int)width, (int)height});
    m_renderGraph = m_diContainer->Register<Wudgine::RenderGraph::Vulkan::VulkanRenderGraph>(m_diContainer->ResolveAndConstruct<Wudgine::RenderGraph::Vulkan::VulkanRenderGraph>());
    // Wu::DI::DIContainer::GetShared()->Register<iTextureManager>(m_diContainer->get<VulkanTextureManager>());
    // m_render = m_diContainer->Register<Wudgine::RenderGraph::Vulkan::RenderOrchestrator>(m_diContainer->ResolveAndConstruct<Wudgine::RenderGraph::Vulkan::RenderOrchestrator>());


//    m_vulkan = std::make_shared<Wudgine::Render::Vulkan::Vulkan>(m_window->GetNativeHandle(), 800, 600);
//    m_renderer = std::make_shared<Wudgine::Render::Vulkan::VulkanRenderer>(*m_vulkan.get());
//    m_renderGraph = std::make_shared<Wudgine::RenderGraph::Vulkan::VulkanRenderGraph>(m_vulkan.get(),
//                                                                                      m_vulkan->getDevice(),
//                                                                                      m_vulkan->getPhysicalDevice());
//        auto nativeHandle = m_window->GetNativeHandle();
//        m_vulkanRenderer->Initialize(width, height, nativeHandle); // Передаем нативный хэндл


// Возвращаем нативный хэндл
    return m_window->GetNativeHandle();
}

iWindow* WudgineShell::getWindow() {
    return m_window.get();
}

void WudgineShell::WindowUpdate() {
    m_window->PollEvents();
    m_wudgineShellContext->RenderProcessUpdate();
}


void WudgineShell::UpdateCefTexture(const void* buffer,
                      int width,
                      int height) {
    if (m_wudgineRuntime != nullptr) {
        m_wudgineRuntime->UpdateCefTexture(buffer, width, height);
    }
}

void WudgineShell::Init() {
    m_wudgineRuntime->Init();
}

void WudgineShell::Run(const std::function<void()>& onRun, const std::function<void(double deltaTime)>& onUpdate) {
// Передаем браузер в окно для обработки событий
//    m_window->SetBrowser(browser);

//    WudgineContainerContext_Internal* wudgineContainerContextInternal = static_cast<WudgineContainerContext_Internal*>(&wudgineContainerContext);
//    m_wudgineContainerContext->SetUpdateCallback();
//    m_self = this->shared_from_this();
    DEBUG::Log("7-1 OK");

#if BUILD_RUNTIME
//    m_wudgineRuntime = std::make_unique<WudgineRuntime>(std::static_pointer_cast<WudgineContainerContext>(p_wudgineContainerContext));
//    WudgineRuntime wudgineRuntime;
//    WudgineRuntime* wudgineRuntime2 = new WudgineRuntime();
//    m_wudgineRuntime = std::make_unique<WudgineRuntime>();
    m_wudgineRuntime->Run(onRun, onUpdate);
//    WudgineRuntime::Init(this);
#elif BUILD_EDITOR
//    WudgineEditor::Init(this->shared_from_this());
//    WudgineEditor.Run();
#endif

}
