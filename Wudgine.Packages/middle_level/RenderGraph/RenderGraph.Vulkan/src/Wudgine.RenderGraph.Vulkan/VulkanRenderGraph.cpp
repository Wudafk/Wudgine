#include "Wudgine.RenderGraph.Vulkan/VulkanRenderGraph.hpp"
#include "Wudgine.RenderGraph.Vulkan/VulkanDrawMeshNode.hpp"
#include "Wudgine.RenderGraph.Vulkan/VulkanDrawUINode.hpp"
#include "Wudgine.Render.Vulkan/VulkanFrameData.hpp"
#include "Wudgine.Render.Vulkan/VulkanRenderer.hpp"
#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include "Wudgine.RenderGraph/RenderGraphContext.hpp"
#include <stdexcept>
#include <iostream>
#include <unordered_map>
#include "Wudgine.Render.Vulkan/Vulkan.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <Wudgine.Graphics/components/Viewport.hpp>

#include "ECS/components/Camera.hpp"

using namespace Wudgine::Render::Vulkan;
using namespace Wudgine::RenderGraph::Vulkan;

VulkanRenderGraph::VulkanRenderGraph(std::shared_ptr<Wudgine::Render::Vulkan::Vulkan> p_vulkan,
                std::shared_ptr<Wudgine::Render::Vulkan::VulkanRenderer> p_vulkanRenderer,
                  std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
                  std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> physicalDevice)
        : m_vulkan(p_vulkan), m_vulkanRenderer(p_vulkanRenderer), m_device(device), m_physicalDevice(physicalDevice) {}

VulkanRenderGraph::~VulkanRenderGraph() = default;

void VulkanRenderGraph::Clear() {
    m_meshNodes.clear();
    m_uiNodes.clear();
}

void VulkanRenderGraph::Submit(const Wudgine::Render::Renderable &renderable) {
    _w();
    this->AddNodeInternal(std::make_unique<Wudgine::RenderGraph::Vulkan::VulkanDrawMeshNode>(
            renderable.meshId,
            renderable.materialId,
            renderable.transform
    ));
}

//#include <glm/gtc/matrix_transform.hpp>
//#include <glm/gtx/quaternion.hpp>

// Создает матрицу модели для объекта (биллборда), который всегда находится перед камерой.
glm::mat4 createBillboardTransformMatrix(const glm::mat4& viewMatrix) {
    // 1. Извлекаем положение камеры из матрицы вида
    // Матрица вида инвертирована по сравнению с матрицей камеры.
    // Положение камеры находится в последнем столбце инвертированной матрицы вида.
    glm::mat4 inverseView = glm::inverse(viewMatrix);
    glm::vec3 cameraPos = glm::vec3(inverseView[3]);

    // 2. Определяем направление, в котором "смотрит" биллборд.
    // Для биллборда, который всегда смотрит на камеру, его forward-вектор должен быть
    // обратным вектору, направленному от биллборда к камере.
    // Если мы хотим, чтобы биллборд был прямо перед камерой, его позиция должна
    // быть смещена от камеры в направлении её "взгляда" (forward-вектора).
    glm::vec3 cameraForward = -glm::vec3(inverseView[2]);

    // 3. Вычисляем позицию биллборда.
    // Мы хотим разместить его прямо перед камерой на определенном расстоянии.
    // Например, на расстоянии 2.0 от камеры.
    const float distance_from_camera = 2.0f;
    glm::vec3 billboardPosition = cameraPos + cameraForward * distance_from_camera;

    // 4. Создаем матрицу трансформации
    // Сначала смещаем объект в рассчитанную позицию
    glm::mat4 modelMatrix = glm::translate(glm::mat4(1.0f), billboardPosition);

    // Затем, чтобы объект всегда смотрел на камеру (т.е. его Z-ось была направлена на камеру),
    // мы можем взять только вращение из матрицы вида.
    // Это гарантирует, что объект не будет вращаться вместе с камерой.
    modelMatrix = glm::mat4(glm::mat3(inverseView));

    // Теперь, чтобы объект был всегда перед камерой, мы просто применяем смещение.
    // Но вращение, полученное из `inverseView`, уже включает смещение.
    // Более простой и эффективный способ:
    glm::mat4 billboardTransform = glm::mat4(1.0f);
    // Берем только вращение из инвертированной матрицы вида
    billboardTransform = glm::inverse(glm::mat4(glm::mat3(viewMatrix)));
    // Теперь добавляем смещение.
    billboardTransform = glm::translate(billboardTransform, glm::vec3(0.0f, 0.0f, -distance_from_camera));

    // Еще проще, если мы хотим разместить его в 3D-пространстве сцены:
    // Мы можем просто создать матрицу модели, которая перемещает объект в точку,
    // находящуюся прямо перед камерой, и масштабирует его.

    // Позиция объекта в мировом пространстве
    // Нам нужна позиция, которая находится на 0.5 метра прямо перед камерой.
    // Зачем? Чтобы он был всегда виден.
    glm::vec3 object_pos = cameraPos + cameraForward * 0.5f;

    // Матрица модели, которая просто перемещает объект.
    // Но этого недостаточно, так как она не будет вращаться с камерой
    // и объект "уйдет" из поля зрения.
    // Вместо этого, давай просто обновим UBO в `VulkanDrawUINode`.
}

glm::mat4 createTransformMatrix(const glm::vec2& position, const glm::vec2& scale, float screenWidth, float screenHeight) {
    // 1. Вычисляем смещение.
    // Твои координаты position (0.5f, 0.5f) — это центр экрана.
    // Для ортографической проекции Vulkan (с нижним левым углом в (0,0)),
    // тебе нужно сместить квад на половину его размера.
    float x = position.x * screenWidth;
    float y = (1.0f - position.y) * screenHeight; // Инвертируем Y для Vulkan
    float z = 0.9f; // Глубина, которую ты передаешь

    glm::mat4 model = glm::mat4(1.0f);

    // 2. Смещаем квад в нужную позицию.
    // Координаты квада от -1 до 1. Сначала нужно перевести их в координаты 0-1,
    // потом масштабировать, и только потом смещать.
    glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(x, y, z));

    // 3. Масштабируем квад до нужного размера.
    // Твой scale (1.0f, 1.0f) должен превратиться в пиксельный размер.
    // Предположим, что 1.0f — это ширина и высота экрана.
    // Вершины от -1 до 1 дают размер 2х2. Значит, нужно умножить на (width/2, height/2).
    float scaledX = scale.x * screenWidth / 2.0f;
    float scaledY = scale.y * screenHeight / 2.0f;
    glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), glm::vec3(scaledX, scaledY, 1.0f));

    // 4. Комбинируем матрицы. Порядок важен! Сначала масштабирование, потом смещение.
    return translationMatrix * scaleMatrix;
}

Math::mat4 VulkanRenderGraph::CreateTransformMatrix(const Math::vec2& position, const Math::vec2& size) {

    // Создаем единичную матрицу как основу
    Math::mat4 transform = Math::mat4(1.0f);

    // 1. Масштабируем:
    // Мы масштабируем UI-квад (который обычно имеет размер 2x2 или 1x1)
    // до нужного размера, указанного в `size`.
    transform = glm::scale(transform, Math::vec3(size.x, size.y, 1.0f));

    // 2. Транслируем:
    // Перемещаем UI-элемент в нужную позицию.
    // NDC-координаты от -1 до 1. Позиция (0,0) в центре, поэтому нужно
    // учесть половину размера, чтобы позиция соответствовала центру элемента.
    transform = glm::translate(transform, Math::vec3(position.x, position.y, 0.0f));

    return transform;
}
Math::mat4 CreateFullscreenTransformMatrix() {
    // Единичная матрица, которая уже представляет полноэкранный квад (от -1 до 1)
    // в NDC-пространстве.
    Math::mat4 transform = Math::mat4(1.0f);

    // В этом случае нет необходимости в масштабировании или трансляции,
    // так как базовый квад (от -1 до 1) уже идеально соответствует
    // границам экрана.

    return transform;
}

Math::mat4 CreateTransformMatrix2(const glm::vec2& position, const glm::vec2& size) {
    // 1. Создаем единичную матрицу
    Math::mat4 transform = Math::mat4(1.0f);

    // 2. Масштабируем:
    // Устанавливаем размер UI-элемента в пикселях.
    // Важно: ваш UI-меш должен быть создан как квад размером 1x1.
    // Если ваш квад имеет размер 2x2, то нужно будет делить на 2.
    transform = glm::scale(transform, Math::vec3(size.x, size.y, 1.0f));

    // 3. Транслируем:
    // Перемещаем UI-элемент в его позицию.
    // В отличие от NDC, пиксельная позиция (0,0) находится в верхнем левом углу.
    // Однако, glm::translate работает с центром объекта, поэтому нам нужно
    // добавить половину размера элемента.
    transform = glm::translate(transform, Math::vec3(position.x + size.x * 0.5f, position.y + size.y * 0.5f, 0.0f));

    return transform;
}

//Math::mat4 VulkanRenderGraph::CreateTransformMatrix(const Math::vec2& position, const Math::vec2& size) {
//    float screenWidth = m_vulkan->getSwapChainExtent()->handle.width;
//    float screenHeight = m_vulkan->getSwapChainExtent()->handle.height;
//    return createTransformMatrix(position, size, screenWidth, screenHeight);
//}



// VulkanDrawUINode.hpp или VulkanDrawUINode.cpp
Math::mat4 CreateUITransformMatrix4(const glm::vec2& position, const glm::vec2& size) {
    Math::mat4 transform = Math::mat4(1.0f);

    // Сначала транслируем, чтобы установить позицию
    // Координаты position.x, position.y - это верхний левый угол
    // Затем масштабируем
    transform = glm::translate(transform, Math::vec3(position.x, position.y, 0.0f));
    transform = glm::scale(transform, Math::vec3(size.x, size.y, 1.0f));

    return transform;
}


void VulkanRenderGraph::Submit(const Wudgine::Render::UIRenderable &renderable) {
    _w();
//    Math::mat4 transform = CreateTransformMatrix(renderable.position, renderable.size);
    this->AddUINodeInternal(std::make_unique<Wudgine::RenderGraph::Vulkan::VulkanDrawUINode>(
            renderable.textureGUID,
            CreateUITransformMatrix4({m_vulkan->getSwapChainExtent()->handle.width/2,m_vulkan->getSwapChainExtent()->handle.height/2}, {m_vulkan->getSwapChainExtent()->handle.width,m_vulkan->getSwapChainExtent()->handle.height})
    ));
}

void VulkanRenderGraph::AddNodeInternal(std::unique_ptr<RenderGraphNode> node) {
    if (node) {
        m_meshNodes.push_back(std::move(node));
    }
}

void VulkanRenderGraph::AddUINodeInternal(std::unique_ptr<RenderGraphNode> node) {
    if (node) {
        m_uiNodes.push_back(std::move(node));
    }
}

template<typename T, typename Func>
void executeIfType(const std::unique_ptr<RenderGraphNode>& node, Func func) {
    if (std::is_same<T, decltype(*node)>::value) {
        // Если типы совпадают, выполняем действие
        func(static_cast<T*>(node.get()));
    }
}

void VulkanRenderGraph::BeginFrame() {
    m_vulkanRenderer->BeginFrame();
    m_isFirstPassOfFrame = true;
}

void VulkanRenderGraph::RenderFrame(const ECS::Camera &camera, const Graphics::Viewport& relativeViewport) {
    // //auto extent = m_vulkan->getSwapChainExtent()->handle;
    // auto swapChainExtent = m_vulkan->getSwapChainExtent()->handle;
    //
    // // 2. Рассчитываем пиксельные координаты из нормализованных (0..1)
    // const glm::vec4& m_globalViewport = {100,100,swapChainExtent.width-200,swapChainExtent.height-200};
    //
    // // 1. Определяем "Мастер-контейнер" (Global Viewport)
    // // Если глобальный вьюпорт не задан (или отрицательный), используем весь экран
    // float containerX = (m_globalViewport.x < 0) ? 0.0f : m_globalViewport.x;
    // float containerY = (m_globalViewport.y < 0) ? 0.0f : m_globalViewport.y;
    // float containerW = (m_globalViewport.z < 0) ? (float)swapChainExtent.width : m_globalViewport.z;
    // float containerH = (m_globalViewport.w < 0) ? (float)swapChainExtent.height : m_globalViewport.w;
    //
    // // 2. Рассчитываем итоговый Viewport относительно контейнера
    // // relativeViewport содержит значения от 0.0 до 1.0
    //
    // // Смещение = Смещение контейнера + (Смещение внутри * Ширину контейнера)
    // float x = containerX + (relativeViewport.x * containerW);
    // float y = containerY + (relativeViewport.y * containerH);
    //
    // // Размер = Процент от ширины контейнера
    // float w = relativeViewport.z * containerW;
    // float h = relativeViewport.w * containerH;
    // 3. Вызываем рендер, передавая рассчитанный Viewport
    // (Вам нужно передать эти x,y,w,h в CompileAndExecute или установить их в Context)
    // CompileAndExecute(std::static_pointer_cast<Render::iRenderer>(m_vulkanRenderer), camera, {x,y,w,h});
    CompileAndExecute(std::static_pointer_cast<Render::iRenderer>(m_vulkanRenderer), camera, ConvertRelativeViewportToGlobalViewport(relativeViewport));
    // CompileAndExecute(std::static_pointer_cast<Render::iRenderer>(m_vulkanRenderer), camera);
    // m_vulkanRenderer->EndFrame();
}

void VulkanRenderGraph::Present() {
    // Выносим презентацию в отдельный метод
    m_vulkanRenderer->EndFrame();
}

glm::vec4 VulkanRenderGraph::ConvertRelativeViewportToGlobalViewport(const Wudgine::Graphics::Viewport& relativeViewport) {

    auto swapChainExtent = m_vulkan->getSwapChainExtent()->handle;

    // 2. Рассчитываем пиксельные координаты из нормализованных (0..1)
    const glm::vec4& m_globalViewport = {100,100,swapChainExtent.width-200,swapChainExtent.height-200};

    // 1. Определяем "Мастер-контейнер" (Global Viewport)
    // Если глобальный вьюпорт не задан (или отрицательный), используем весь экран
    float containerX = (m_globalViewport.x < 0) ? 0.0f : m_globalViewport.x;
    float containerY = (m_globalViewport.y < 0) ? 0.0f : m_globalViewport.y;
    float containerW = (m_globalViewport.z < 0) ? (float)swapChainExtent.width : m_globalViewport.z;
    float containerH = (m_globalViewport.w < 0) ? (float)swapChainExtent.height : m_globalViewport.w;

    // 2. Рассчитываем итоговый Viewport относительно контейнера
    // relativeViewport содержит значения от 0.0 до 1.0

    // Смещение = Смещение контейнера + (Смещение внутри * Ширину контейнера)
    float x = containerX + (relativeViewport.x * containerW);
    float y = containerY + (relativeViewport.y * containerH);

    float w = relativeViewport.width * containerW;
    float h = relativeViewport.height * containerH;

    return {x,y,w,h};
}

void VulkanRenderGraph::ExecuteViewportRender(
    const Wudgine::Graphics::Viewport& p_viewport,
    const ECS::Camera* camera,
    const Wudgine::Graphics::WebView* webView
) {
    // const ECS::Camera* camera2 = &camera;
    // const ECS::Camera* webView = nullptr;

    // Проверяем наличие 3D-контента (должны быть меши и должна быть камера)
    bool shouldRender3D = camera != nullptr && !m_meshNodes.empty();
    // Проверяем наличие 2D-контента (должен быть флаг UI и UI-ноды)
    bool shouldRender2D = webView != nullptr && !m_uiNodes.empty();

    std::cout << "1 OKEQWEQWE " << std::endl;

    if (!shouldRender3D && !shouldRender2D) {
        return;
    }

    const auto viewportArea = ConvertRelativeViewportToGlobalViewport(p_viewport);

     const std::shared_ptr<Wudgine::Render::iRenderer> p_renderer = std::static_pointer_cast<Render::iRenderer>(m_vulkanRenderer);
    std::shared_ptr<Wudgine::Render::Vulkan::VulkanRenderer> vulkanRenderer = std::static_pointer_cast<Wudgine::Render::Vulkan::VulkanRenderer>(p_renderer);
    _w();

    // 1. **НОВОЕ**: Получаем и сбрасываем пул через VulkanRenderer
    // (который в свою очередь делегирует вызов менеджеру пулов)
    vulkanRenderer->ResetCurrentDescriptorPool();
    _w();

    auto swapChainExtent = m_vulkan->getSwapChainExtent()->handle;

    auto commandBuffer = _w(vulkanRenderer->GetCommandBuffer());

    VkViewport viewport{};
    viewport.x = viewportArea.x;
    viewport.y = viewportArea.y;
    viewport.width = viewportArea.z;
    viewport.height = viewportArea.w;
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    vkCmdSetViewport(*commandBuffer, 0, 1, &viewport);

    // Защита от деления на ноль (если свернули окно)
    if (viewport.width <= 0 || viewport.height <= 0) return;


    // 2. Рассчитываем соотношение сторон ИМЕННО ДЛЯ ЭТОЙ ОБЛАСТИ
    float aspectRatio = viewport.width / viewport.height; //m_vulkan->getSwapChainExtent()->handle.width / (float)m_vulkan->getSwapChainExtent()->handle.height

    // Создаём матрицы View и Projection
    // 2. Настраиваем матрицу View
    glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 0.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    // 3. Настраиваем матрицу Projection
    glm::mat4 proj = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
    // 4. КРИТИЧНОЕ ИСПРАВЛЕНИЕ: Переворачиваем ось Y для Vulkan
    proj[1][1] *= -1;

    view = camera->view;
    // proj = camera.projection;
    _w();

    auto fullScreenExtent = m_vulkan->getSwapChainExtent()->handle;
    auto fullScreenWidth = fullScreenExtent.width;
    auto fullScreenHeight = fullScreenExtent.height;
    glm::mat4 orthoProj;
    if (false) {
        float left = 0;
        float right = viewport.width/2;
        float top = viewport.y;
        float bottom = viewport.y + viewport.height;

        // Матрица проекции
        orthoProj = glm::ortho(left, right, bottom, top, -1.0f, 1.0f);
    } else {
        orthoProj = glm::ortho(0.0f, (float)fullScreenWidth ,//m_vulkan->getSwapChainExtent()->handle.width
                                     (float)fullScreenHeight,//m_vulkan->getSwapChainExtent()->handle.height
                                     0.0f,
                                     -1.0f, 1.0f);
    }

    auto qwe = vulkanRenderer->getDIContainer()->get<VulkanFrameData>();
    uint32_t currentFrame = qwe->GetCurrentFrameIndex();
    _w();

    // 1. Создаём базовый контекст
    RenderGraphContext context = {
            .commandBuffer = static_cast<void*>(vulkanRenderer->GetCommandBuffer()),
            .renderer = vulkanRenderer.get(),
            .objectIndex = 0, // ✅ ИНИЦИАЛИЗИРУЕМ СЧЕТЧИК
            .descriptorPool = vulkanRenderer->GetDescriptorPool(currentFrame),
            .currentFrame = currentFrame, // ✅ ДОБАВЛЯЕМ ТЕКУЩИЙ КАДР
            .viewMatrix = view, //glm::mat4(1.0f), // UI не нужна матрица вида
            .perspectiveProjectionMatrix = proj,
            .orthographicProjectionMatrix = orthoProj,
            .renderPass = nullptr,
    };


//    uint32_t currentObjectIndex = 0; // ✅ Начинаем счетчик

    // Создаем изменяемую копию контекста
//    RenderGraphContext mutableContext = context;

//    auto currentFrameIndex = vulkanRenderer.GetCurrentImageIndex();

    _w();

    // 1. Render Area — ВСЕГДА на весь экран для первого прохода!
    // Даже если камера смотрит в маленькое окошко 10x10 пикселей.
    // Это заставит Vulkan залить весь экран цветом очистки.

    // 2. Scissor — ограничивает область, где рисуются треугольники.
    // Вот здесь мы задаем размеры вашего конкретного Viewport'а.
    VkRect2D scissor{};
    scissor.offset = {static_cast<int32_t>(viewportArea.x), static_cast<int32_t>(viewportArea.y)};
    scissor.extent = {static_cast<uint32_t>(viewportArea.z), static_cast<uint32_t>(viewportArea.w)};

    VkRect2D renderPassArea{};

    // 3. Запускаем Render Pass
    // Если m_isFirstPassOfFrame == true, то renderPassArea (весь экран) зальется черным.
    if (m_isFirstPassOfFrame) {
        VkRect2D fullRenderPassArea{};
        fullRenderPassArea.offset = {0, 0};
        fullRenderPassArea.extent = m_vulkan->getSwapChainExtent()->handle;

        renderPassArea = fullRenderPassArea;
    } else {
        renderPassArea = scissor;
    }
    _w(vulkanRenderer->BeginRenderPass(*commandBuffer, renderPassArea, m_isFirstPassOfFrame));

    m_isFirstPassOfFrame = false;

    vkCmdSetViewport(*commandBuffer, 0, 1, &viewport);
    vkCmdSetScissor(*commandBuffer, 0, 1, &scissor);

    for (const auto& node : m_meshNodes) {
        node->Execute(context);
        // ✅ ИНКРЕМЕНТИРУЕМ СЧЕТЧИК ДЛЯ СЛЕДУЮЩЕГО ОБЪЕКТА
        context.objectIndex++;
    }

    vkCmdNextSubpass(*commandBuffer, VK_SUBPASS_CONTENTS_INLINE);

    // if (shouldRender2D) {
        for (const auto& node : m_uiNodes) {
            node->Execute(context);
            // ✅ ИНКРЕМЕНТИРУЕМ СЧЕТЧИК ДЛЯ СЛЕДУЮЩЕГО ОБЪЕКТА
            context.objectIndex++;
        }
    // }

    vulkanRenderer->EndRenderPass(*commandBuffer);

//     // RenderFrame(*camera, p_viewport);
//     // return;
//     // Проверяем наличие 3D-контента (должны быть меши и должна быть камера)
//     bool shouldRender3D = camera != nullptr && !m_meshNodes.empty();
//     // Проверяем наличие 2D-контента (должен быть флаг UI и UI-ноды)
//     bool shouldRender2D = webView != nullptr && !m_uiNodes.empty();
//
//     std::cout << "1 OKEQWEQWE " << std::endl;
//
//     if (!shouldRender3D && !shouldRender2D) {
//         return;
//     }
//
//     const auto viewportArea = ConvertRelativeViewportToGlobalViewport(p_viewport);
//
//     const std::shared_ptr<Wudgine::Render::iRenderer> p_renderer = std::static_pointer_cast<Render::iRenderer>(m_vulkanRenderer);
//     std::shared_ptr<Wudgine::Render::Vulkan::VulkanRenderer> vulkanRenderer = std::static_pointer_cast<Wudgine::Render::Vulkan::VulkanRenderer>(p_renderer);
//     _w();
//
//     // 1. **НОВОЕ**: Получаем и сбрасываем пул через VulkanRenderer
//     // (который в свою очередь делегирует вызов менеджеру пулов)
//     vulkanRenderer->ResetCurrentDescriptorPool();
//     _w();
//
//     auto swapChainExtent = m_vulkan->getSwapChainExtent()->handle;
//
//     auto commandBuffer = _w(vulkanRenderer->GetCommandBuffer());
//
//     VkViewport viewport{};
//     viewport.x = viewportArea.x;
//     viewport.y = viewportArea.y;
//     viewport.width = viewportArea.z;
//     viewport.height = viewportArea.w;
//     viewport.minDepth = 0.0f;
//     viewport.maxDepth = 1.0f;
//     vkCmdSetViewport(*commandBuffer, 0, 1, &viewport);
//
//     // Защита от деления на ноль (если свернули окно)
//     if (viewport.width <= 0 || viewport.height <= 0) return;
//
//
//     // 2. Рассчитываем соотношение сторон ИМЕННО ДЛЯ ЭТОЙ ОБЛАСТИ
//     float aspectRatio = viewport.width / viewport.height; //m_vulkan->getSwapChainExtent()->handle.width / (float)m_vulkan->getSwapChainExtent()->handle.height
//
//     // // Создаём матрицы View и Projection
//     // // 2. Настраиваем матрицу View
//     // glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 0.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
//     // // 3. Настраиваем матрицу Projection
//     // glm::mat4 proj = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
//     // // 4. КРИТИЧНОЕ ИСПРАВЛЕНИЕ: Переворачиваем ось Y для Vulkan
//     // proj[1][1] *= -1;
//     //
//     // view = camera->view;
//
//     glm::mat4 view = glm::mat4(1.0f);
//     glm::mat4 proj = glm::mat4(1.0f);
//
//     if (shouldRender3D) {
//
//         // Создаём матрицы View и Projection
//         // 2. Настраиваем матрицу View
//         view = glm::lookAt(glm::vec3(0.0f, 0.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
//         view = camera->view;
//
//         // 3. Настраиваем матрицу Projection
//         proj = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
//         // 4. КРИТИЧНОЕ ИСПРАВЛЕНИЕ: Переворачиваем ось Y для Vulkan
//         proj[1][1] *= -1;
//     }
//
//
//     // proj = camera.projection;
//     _w();
//
//     auto fullScreenExtent = m_vulkan->getSwapChainExtent()->handle;
//     auto fullScreenWidth = fullScreenExtent.width;
//     auto fullScreenHeight = fullScreenExtent.height;
//     glm::mat4 orthoProj;
//     if (false) {
//         float left = 0;
//         float right = viewport.width/2;
//         float top = viewport.y;
//         float bottom = viewport.y + viewport.height;
//
//         // Матрица проекции
//         orthoProj = glm::ortho(left, right, bottom, top, -1.0f, 1.0f);
//     } else {
//         orthoProj = glm::ortho(0.0f, (float)fullScreenWidth ,//m_vulkan->getSwapChainExtent()->handle.width
//                                      (float)fullScreenHeight,//m_vulkan->getSwapChainExtent()->handle.height
//                                      0.0f,
//                                      -1.0f, 1.0f);
//     }
//
//     auto qwe = vulkanRenderer->getDIContainer()->get<VulkanFrameData>();
//     uint32_t currentFrame = qwe->GetCurrentFrameIndex();
//     _w();
//
//     // 1. Создаём базовый контекст
//     RenderGraphContext context = {
//             .commandBuffer = static_cast<void*>(vulkanRenderer->GetCommandBuffer()),
//             .renderer = vulkanRenderer.get(),
//             .objectIndex = 0, // ✅ ИНИЦИАЛИЗИРУЕМ СЧЕТЧИК
//             .descriptorPool = vulkanRenderer->GetDescriptorPool(currentFrame),
//             .currentFrame = currentFrame, // ✅ ДОБАВЛЯЕМ ТЕКУЩИЙ КАДР
//             .viewMatrix = view, //glm::mat4(1.0f), // UI не нужна матрица вида
//             .perspectiveProjectionMatrix = proj,
//             .orthographicProjectionMatrix = orthoProj,
//             .renderPass = nullptr,
//     };
//
//
// //    uint32_t currentObjectIndex = 0; // ✅ Начинаем счетчик
//
//     // Создаем изменяемую копию контекста
// //    RenderGraphContext mutableContext = context;
//
// //    auto currentFrameIndex = vulkanRenderer.GetCurrentImageIndex();
//
//     _w();
//
//     // 1. Render Area — ВСЕГДА на весь экран для первого прохода!
//     // Даже если камера смотрит в маленькое окошко 10x10 пикселей.
//     // Это заставит Vulkan залить весь экран цветом очистки.
//
//     // 2. Scissor — ограничивает область, где рисуются треугольники.
//     // Вот здесь мы задаем размеры вашего конкретного Viewport'а.
//     VkRect2D scissor{};
//     scissor.offset = {static_cast<int32_t>(viewportArea.x), static_cast<int32_t>(viewportArea.y)};
//     scissor.extent = {static_cast<uint32_t>(viewportArea.z), static_cast<uint32_t>(viewportArea.w)};
//
//     VkRect2D renderPassArea{};
//
//     // 3. Запускаем Render Pass
//     // Если m_isFirstPassOfFrame == true, то renderPassArea (весь экран) зальется черным.
//     if (m_isFirstPassOfFrame) {
//         VkRect2D fullRenderPassArea{};
//         fullRenderPassArea.offset = {0, 0};
//         fullRenderPassArea.extent = m_vulkan->getSwapChainExtent()->handle;
//
//         renderPassArea = fullRenderPassArea;
//     } else {
//         renderPassArea = scissor;
//     }
//     _w(vulkanRenderer->BeginRenderPass(*commandBuffer, renderPassArea, m_isFirstPassOfFrame));
//
//     m_isFirstPassOfFrame = false;
//
//     vkCmdSetViewport(*commandBuffer, 0, 1, &viewport);
//     vkCmdSetScissor(*commandBuffer, 0, 1, &scissor);
//
//
//     if (shouldRender3D) {
//         for (const auto& node : m_meshNodes) {
//             node->Execute(context);
//             // ✅ ИНКРЕМЕНТИРУЕМ СЧЕТЧИК ДЛЯ СЛЕДУЮЩЕГО ОБЪЕКТА
//             context.objectIndex++;
//         }
//     }
//
//
//     if (shouldRender2D) {
//         vkCmdNextSubpass(*commandBuffer, VK_SUBPASS_CONTENTS_INLINE);
//
//         // for (const auto& node : m_uiNodes) {
//         //     node->Execute(context);
//         //     // ✅ ИНКРЕМЕНТИРУЕМ СЧЕТЧИК ДЛЯ СЛЕДУЮЩЕГО ОБЪЕКТА
//         //     context.objectIndex++;
//         // }
//
//     }
//
//
//     vulkanRenderer->EndRenderPass(*commandBuffer);
}

void VulkanRenderGraph::CompileAndExecute(std::shared_ptr<Wudgine::Render::iRenderer> p_renderer, const ECS::Camera &camera, const glm::vec4& viewportArea) {
    _w();
    // if (m_meshNodes.empty() && m_uiNodes.empty()) {
    //     return;
    // }

    // const std::shared_ptr<Wudgine::Render::iRenderer> p_renderer = std::static_pointer_cast<Render::iRenderer>(m_vulkanRenderer);
    _w();

    const ECS::Camera* camera2 = &camera;
    const ECS::Camera* webView = nullptr;

    // Проверяем наличие 3D-контента (должны быть меши и должна быть камера)
    bool shouldRender3D = camera2 != nullptr && !m_meshNodes.empty();
    // Проверяем наличие 2D-контента (должен быть флаг UI и UI-ноды)
    bool shouldRender2D = webView != nullptr && !m_uiNodes.empty();

    std::cout << "1 OKEQWEQWE " << std::endl;

    if (!shouldRender3D && !shouldRender2D) {
        return;
    }

    // const auto viewportArea = ConvertRelativeViewportToGlobalViewport(p_viewport);

    std::shared_ptr<Wudgine::Render::Vulkan::VulkanRenderer> vulkanRenderer = std::static_pointer_cast<Wudgine::Render::Vulkan::VulkanRenderer>(p_renderer);
    _w();

    // 1. **НОВОЕ**: Получаем и сбрасываем пул через VulkanRenderer
    // (который в свою очередь делегирует вызов менеджеру пулов)
    vulkanRenderer->ResetCurrentDescriptorPool();
    _w();

    auto swapChainExtent = m_vulkan->getSwapChainExtent()->handle;

    auto commandBuffer = _w(vulkanRenderer->GetCommandBuffer());

    VkViewport viewport{};
    viewport.x = viewportArea.x;
    viewport.y = viewportArea.y;
    viewport.width = viewportArea.z;
    viewport.height = viewportArea.w;
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    vkCmdSetViewport(*commandBuffer, 0, 1, &viewport);

    // Защита от деления на ноль (если свернули окно)
    if (viewport.width <= 0 || viewport.height <= 0) return;


    // 2. Рассчитываем соотношение сторон ИМЕННО ДЛЯ ЭТОЙ ОБЛАСТИ
    float aspectRatio = viewport.width / viewport.height; //m_vulkan->getSwapChainExtent()->handle.width / (float)m_vulkan->getSwapChainExtent()->handle.height

    // Создаём матрицы View и Projection
    // 2. Настраиваем матрицу View
    glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 0.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    // 3. Настраиваем матрицу Projection
    glm::mat4 proj = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
    // 4. КРИТИЧНОЕ ИСПРАВЛЕНИЕ: Переворачиваем ось Y для Vulkan
    proj[1][1] *= -1;

    view = camera.view;
    // proj = camera.projection;
    _w();

    auto fullScreenExtent = m_vulkan->getSwapChainExtent()->handle;
    auto fullScreenWidth = fullScreenExtent.width;
    auto fullScreenHeight = fullScreenExtent.height;
    glm::mat4 orthoProj;
    if (false) {
        float left = 0;
        float right = viewport.width/2;
        float top = viewport.y;
        float bottom = viewport.y + viewport.height;

        // Матрица проекции
        orthoProj = glm::ortho(left, right, bottom, top, -1.0f, 1.0f);
    } else {
        orthoProj = glm::ortho(0.0f, (float)fullScreenWidth ,//m_vulkan->getSwapChainExtent()->handle.width
                                     (float)fullScreenHeight,//m_vulkan->getSwapChainExtent()->handle.height
                                     0.0f,
                                     -1.0f, 1.0f);
    }

    auto qwe = vulkanRenderer->getDIContainer()->get<VulkanFrameData>();
    uint32_t currentFrame = qwe->GetCurrentFrameIndex();
    _w();

    // 1. Создаём базовый контекст
    RenderGraphContext context = {
            .commandBuffer = static_cast<void*>(vulkanRenderer->GetCommandBuffer()),
            .renderer = vulkanRenderer.get(),
            .objectIndex = 0, // ✅ ИНИЦИАЛИЗИРУЕМ СЧЕТЧИК
            .descriptorPool = vulkanRenderer->GetDescriptorPool(currentFrame),
            .currentFrame = currentFrame, // ✅ ДОБАВЛЯЕМ ТЕКУЩИЙ КАДР
            .viewMatrix = view, //glm::mat4(1.0f), // UI не нужна матрица вида
            .perspectiveProjectionMatrix = proj,
            .orthographicProjectionMatrix = orthoProj,
            .renderPass = nullptr,
    };


//    uint32_t currentObjectIndex = 0; // ✅ Начинаем счетчик

    // Создаем изменяемую копию контекста
//    RenderGraphContext mutableContext = context;

//    auto currentFrameIndex = vulkanRenderer.GetCurrentImageIndex();

    _w();

    // 1. Render Area — ВСЕГДА на весь экран для первого прохода!
    // Даже если камера смотрит в маленькое окошко 10x10 пикселей.
    // Это заставит Vulkan залить весь экран цветом очистки.

    // 2. Scissor — ограничивает область, где рисуются треугольники.
    // Вот здесь мы задаем размеры вашего конкретного Viewport'а.
    VkRect2D scissor{};
    scissor.offset = {static_cast<int32_t>(viewportArea.x), static_cast<int32_t>(viewportArea.y)};
    scissor.extent = {static_cast<uint32_t>(viewportArea.z), static_cast<uint32_t>(viewportArea.w)};

    VkRect2D renderPassArea{};

    // 3. Запускаем Render Pass
    // Если m_isFirstPassOfFrame == true, то renderPassArea (весь экран) зальется черным.
    if (m_isFirstPassOfFrame) {
        VkRect2D fullRenderPassArea{};
        fullRenderPassArea.offset = {0, 0};
        fullRenderPassArea.extent = m_vulkan->getSwapChainExtent()->handle;

        renderPassArea = fullRenderPassArea;
    } else {
        renderPassArea = scissor;
    }
    _w(vulkanRenderer->BeginRenderPass(*commandBuffer, renderPassArea, m_isFirstPassOfFrame));

    m_isFirstPassOfFrame = false;

    vkCmdSetViewport(*commandBuffer, 0, 1, &viewport);
    vkCmdSetScissor(*commandBuffer, 0, 1, &scissor);

    for (const auto& node : m_meshNodes) {
        node->Execute(context);
        // ✅ ИНКРЕМЕНТИРУЕМ СЧЕТЧИК ДЛЯ СЛЕДУЮЩЕГО ОБЪЕКТА
        context.objectIndex++;
    }

    vkCmdNextSubpass(*commandBuffer, VK_SUBPASS_CONTENTS_INLINE);

    for (const auto& node : m_uiNodes) {
        node->Execute(context);
        // ✅ ИНКРЕМЕНТИРУЕМ СЧЕТЧИК ДЛЯ СЛЕДУЮЩЕГО ОБЪЕКТА
        context.objectIndex++;
    }


    vulkanRenderer->EndRenderPass(*commandBuffer);
}