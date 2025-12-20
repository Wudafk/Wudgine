#pragma once

#include <random>

#import "Wudgine.Container/WudgineContainerContext.hpp"
#import "Wudgine.Asset/Vertex.hpp"
#import "Wudgine.Asset/AssetRegistry.hpp"
#import "Wudgine.Asset/iAsset.hpp"
#import "Wudgine.Asset.Mesh/Types/MeshAsset.hpp"
#import "Wudgine.Asset.Material/Types/MaterialAsset.hpp"
#import "Wudgine.Asset.Setup/ModulesSetup.hpp"
#import "Wudgine.Math/Math.hpp"
#import "Wudgine.Engine/Engine.hpp"
#import "Wudgine.Render/iMeshManager.hpp"
#import "Wudgine.Render/iMaterialManager.hpp"
#import "Wudgine.Graphics/Module.hpp"
#import "ECS/systems/GameLoopSystem.hpp"
#import "ECS/System/iSystem.hpp"
#include "Wudgine.Render/Renderable.hpp"
#include "Wudgine.Render/UIRenderable.hpp"
#include "Debug/SignalHandler.hpp"
#include "Wudgine.Render/iTextureManager.hpp"

#include "stb_image.h"
#include "ECS/components/Camera.hpp"
#include "ECS/components/RectTransform.hpp"
#include "ECS/components/WorldCamera.hpp"
#include "Gameplay/components/Position.hpp"
#include "Gameplay/components/Rotation.hpp"
#include "Gameplay/components/ScreenPosition.hpp"
#include "Wudgine.Core/WudgineCore.hpp"
#include "Wudgine.Graphics/components/AngularVelocity.hpp"
#include "Wudgine.Graphics/components/CircularMotion.hpp"
#include "Wudgine.Graphics/components/CircularMotionProcessComponent.hpp"
#include "Wudgine.Graphics/components/MeshRenderer.hpp"
#include "Wudgine.Graphics/systemGroups/DrawRenderSystemGroup.hpp"
#include "Wudgine.Graphics/systems/WorldToScreenSystem.hpp"
using namespace Wudgine::Engine;
using namespace Wudgine::Asset;



class ShellSystem : public iSystem<Sorting<>, Filter<>, Constructor<WudgineContainerContext, GameLoopSystem>> {
public:
    ShellSystem(std::shared_ptr<WudgineContainerContext> p_containerContext, std::shared_ptr<GameLoopSystem> p_gameLoopSystem) : m_containerContext(p_containerContext), m_gameLoopSystem(p_gameLoopSystem) {}
    // CONSTRUCTOR_ARGS_NEW(ShellSystem, WudgineContainerContext, GameLoopSystem);
    SYSTEM_DEPENDENCIES(UpdateInGroup<Wudgine::Graphics::DrawRenderSystemGroup>, UpdateBefore<Wudgine::Graphics::WorldToScreenSystem>)

    void Update(double deltaTime) {
        if (m_containerContext->ShouldClose()) {
            m_gameLoopSystem->RequestQuit();
            return;
        }
        // DEBUG::Info("ShellSystem::Update");
        m_containerContext->WindowUpdate();
    }
private:
    std::shared_ptr<WudgineContainerContext> m_containerContext;
    std::shared_ptr<GameLoopSystem> m_gameLoopSystem;
};


class WudgineRuntime {
private:
    static std::shared_ptr<WorldManager> _worldManager;
    static std::shared_ptr<World> _appWorld;
    static std::shared_ptr<WudgineContainerContext> _containerContext;
public:
//    static void Init(std::shared_ptr<WudgineContainerContext>& p_containerContext) {
//        WudgineRuntime wudgineRuntime(p_containerContext);
//        wudgineRuntime.Run();
//    }
    std::shared_ptr<WudgineContainerContext> m_containerContext;
    // std::shared_ptr<ShellSystem> m_shellSystem;
    std::shared_ptr<GameLoopSystem> m_gameLoopSystem;
    std::shared_ptr<Wudgine::Engine::Engine> m_engine;
    std::shared_ptr<World> m_world;
    std::shared_ptr<WorldManager> m_worldManager;

    static const std::shared_ptr<Wu::DI::DIContainer> GetDIContainer() {
        DEBUG::Info("-1 hah this my log");
        if (_containerContext) {
        DEBUG::Info("-122 hah this my log");

        }
        auto renderer = _containerContext->GetRenderer();
        DEBUG::Info("-2 hah this my log");

        return renderer->getDIContainer();
    }

    static const std::shared_ptr<World> GetAppWorld() {
        return _appWorld;
    }

    WudgineRuntime(std::shared_ptr<WudgineContainerContext> p_containerContext) : m_containerContext(std::move(p_containerContext)) {
        DEBUG::Info("-9 hah this my log");

        _containerContext = m_containerContext;
    }
    ~WudgineRuntime() {
//        // Очистка ресурсов в правильном порядке
//        if (m_vulkanRenderer) {
////            m_vulkanRenderer->Shutdown();
//        }
//        // m_window будет уничтожено автоматически
    }


// Вспомогательная функция для чтения файла в буфер памяти
    static std::vector<char> readFile(const std::string& filename) {
        std::ifstream file(filename, std::ios::ate | std::ios::binary);

        if (!file.is_open()) {
            DEBUG::Throw("Не удалось открыть файл: " + filename);
        }

        size_t fileSize = (size_t)file.tellg();
        std::vector<char> buffer(fileSize);

        file.seekg(0);
        file.read(buffer.data(), fileSize);

        file.close();
        return buffer;
    }

    void loadTextureFromFile(const Wudgine::Asset::Texture::TextureId& textureId, const std::string& filePath) {
        _w();
        int texWidth, texHeight, texChannels;
        stbi_uc* pixels = nullptr;

            // 1. Читаем весь файл в буфер в памяти
            std::vector<char> fileData = readFile(filePath);

            // 2. Декодируем данные изображения из буфера
            pixels = stbi_load_from_memory(
                    reinterpret_cast<const stbi_uc*>(fileData.data()),
                    fileData.size(),
                    &texWidth,
                    &texHeight,
                    &texChannels,
                    STBI_rgb_alpha
            );

            if (!pixels) {
                DEBUG::Error("Не удалось загрузить изображение из файла: " + filePath);
                return;
            }
        _w();

        auto textureManager = m_containerContext->GetRendererPtr()->getDIContainer()->get<iTextureManager>();
        _w();

            // 3. Вызываем твой метод, передавая ему декодированные пиксели
        _w(textureManager->UpdateTextureBuffer(textureId, static_cast<void*>(pixels), texWidth, texHeight));
        _w();

//
//        } catch (const std::runtime_error& e) {
//            DEBUG::Error(e.what());
//        }

        // 4. Обязательно освобождаем память, выделенную stb_image
        if (pixels) {
            stbi_image_free(pixels);
        }
    }

    void UpdateCefTexture(const void* buffer,
                                        int width,
                                        int height) {
        auto textureManager = m_containerContext->GetRendererPtr()->getDIContainer()->get<iTextureManager>();
        auto textureId = Wudgine::Asset::Texture::TextureId(AssetGUID::FromPath("/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/meshes/Cube/Cube_BaseColor2.png"));
        _w(textureManager->UpdateTextureBuffer(textureId, buffer, width, height));

//        return;
//                loadTextureFromFile(Wudgine::Asset::Texture::TextureId(Wudgine::Render::UI_TEXTURE_GUID), "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/meshes/Cube/Cube_MetallicRoughness2.png");
    }

    std::shared_ptr<Wudgine::Engine::Engine> getEngine() {
        return m_engine;
    }


    void Init() {
        Wudgine::Initialize();

        m_engine = std::make_shared<Wudgine::Engine::Engine>();
        m_engine->Initialize();
        m_worldManager = m_engine->getWorldManager();
        auto worldId = m_worldManager->createWorld();

        // m_engine->SetupLikeSingleWorld(worldId);

        m_world = m_worldManager->getWorld(worldId);
        _appWorld = m_world;
    }
    void Run(const std::function<void()>& onRun, const std::function<void(double deltaTime)>& onUpdate) {
        _w();
        DEBUG::Log("7-1-2 OK");

        auto renderer = m_containerContext->GetRenderer();
        auto renderGraph = m_containerContext->GetRenderGraph();

        auto meshManager = _w(renderer->getDIContainer()->get<iMeshManager>());
        auto materialManager = _w(renderer->getDIContainer()->get<iMaterialManager>());

        auto assetRegistryPtr = renderer->getDIContainer()->get<AssetRegistry>();

        auto& assetRegistry = *assetRegistryPtr;

        _w(Wudgine::Asset::ModulesSetup(assetRegistry));

        materialManager->PrepareBuiltinAssets();

        // auto myMaterial = _w((assetRegistry.GetOrLoad<Wudgine::Asset::Material::MaterialAsset>("/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/materials/base.mat")));
        // auto cubeMesh = assetRegistry.GetOrLoad<Wudgine::Asset::Mesh::MeshAsset>("/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/meshes/Cube/Cube.gltf");

        std::shared_ptr<iRenderer> qwe = m_containerContext->GetRendererPtr();
        auto container = m_world->getContainer();
        container->Register(qwe);

        m_world->getContainer()->Register(m_containerContext->GetRenderGraphPtr());
        auto textureManager = m_containerContext->GetRendererPtr()->getDIContainer()->get<iTextureManager>();
        m_world->getContainer()->Register(textureManager);
        m_world->getContainer()->Register(materialManager);

        auto window = m_containerContext->GetWindowPtr();
        m_world->getContainer()->Register(window);


        m_gameLoopSystem = std::make_unique<GameLoopSystem>(m_world);

        // m_shellSystem = std::make_shared<ShellSystem>(m_containerContext, m_gameLoopSystem);

        m_world->getContainer()->Register(m_containerContext);
        m_world->getContainer()->Register(m_gameLoopSystem);

        m_world->getSystemManager()->RegisterSystem<ShellSystem>();

        Wudgine::Graphics::AddModule(*m_world->getSystemManager());
        m_world->getSystemManager()->SetupGroups();

        auto& entityManager = *m_world->getEntityManager();

        // meshManager->PrepareMesh(cubeMesh);
        //
        // materialManager->PrepareMaterial(myMaterial);
        //
        //
        // auto cubeEntity = entityManager.createEntity();
        // entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity, cubeMesh->getId(), myMaterial->getId());
        // entityManager.addComponent<Gameplay::Position>(cubeEntity, -2, 0, 0);
        // entityManager.addComponent<Gameplay::Rotation>(cubeEntity, 0, 0, 0, 1);
        // entityManager.addComponent<Gameplay::CircularMotion>(cubeEntity, 0, 0, 0, false, 9, 3, 0, 0, 1);
        // entityManager.addComponent<Gameplay::CircularMotionProcessComponent>(cubeEntity);
        // entityManager.addComponent<Gameplay::AngularVelocity>(cubeEntity, -2, 2, 2);
        // entityManager.addComponent<Gameplay::ScreenPosition>(cubeEntity, 0, 0);
        //
        // auto cubeEntity2 = entityManager.createEntity();
        // entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity2, cubeMesh->getId(), myMaterial->getId());
        // entityManager.addComponent<Gameplay::Position>(cubeEntity2, 2, 0, 0);
        // entityManager.addComponent<Gameplay::Rotation>(cubeEntity2, 0, 0, 0, 1);
        // entityManager.addComponent<Gameplay::CircularMotion>(cubeEntity2, 0, 0, 0, false, 9, 3, 1, 0, 0);
        // entityManager.addComponent<Gameplay::CircularMotionProcessComponent>(cubeEntity2);
        // entityManager.addComponent<Gameplay::AngularVelocity>(cubeEntity2, 2, 2, 2);
        // entityManager.addComponent<Gameplay::ScreenPosition>(cubeEntity2, 0, 0);
        //
        // auto cubeEntity3 = entityManager.createEntity();
        // entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity3, cubeMesh->getId(), myMaterial->getId());
        // entityManager.addComponent<Gameplay::Position>(cubeEntity3, 2, 0, 0);
        // entityManager.addComponent<Gameplay::Rotation>(cubeEntity3, 0, 0, 0, 1);
        // entityManager.addComponent<Gameplay::CircularMotion>(cubeEntity3, 0, 0, 0, false, 9, 3, 0, 1, 0);
        // entityManager.addComponent<Gameplay::CircularMotionProcessComponent>(cubeEntity3);
        // entityManager.addComponent<Gameplay::AngularVelocity>(cubeEntity3, 2, 2, 2);
        // entityManager.addComponent<Gameplay::ScreenPosition>(cubeEntity3, 0, 0);
        //
        //
        // auto cubeEntity_1 = entityManager.createEntity();
        // entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity_1, cubeMesh->getId(), myMaterial->getId());
        // entityManager.addComponent<Gameplay::Position>(cubeEntity_1, 10, 0, 10);
        // entityManager.addComponent<Gameplay::Rotation>(cubeEntity_1, 0, 0, 0, 1);
        //
        // auto cubeEntity_2 = entityManager.createEntity();
        // entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity_2, cubeMesh->getId(), myMaterial->getId());
        // entityManager.addComponent<Gameplay::Position>(cubeEntity_2, -10, 0, 10);
        // entityManager.addComponent<Gameplay::Rotation>(cubeEntity_2, 0, 0, 0, 1);
        //
        // auto cubeEntity_3 = entityManager.createEntity();
        // entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity_3, cubeMesh->getId(), myMaterial->getId());
        // entityManager.addComponent<Gameplay::Position>(cubeEntity_3, -10, 0, -10);
        // entityManager.addComponent<Gameplay::Rotation>(cubeEntity_3, 0, 0, 0, 1);
        //
        // auto cubeEntity_4 = entityManager.createEntity();
        // entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity_4, cubeMesh->getId(), myMaterial->getId());
        // entityManager.addComponent<Gameplay::Position>(cubeEntity_4, 10, 0, -10);
        // entityManager.addComponent<Gameplay::Rotation>(cubeEntity_4, 0, 0, 0, 1);
        //
        // // for (int i = 0; i < 300; ++i) {
        // //     std::random_device rd;
        // //     std::mt19937 gen(rd());
        // //
        // //     // 2. Создание распределения
        // //     // std::uniform_int_distribution<int> - равномерное распределение целых чисел.
        // //     // Здесь мы задаём диапазон от 1 до 100 включительно.
        // //     std::uniform_int_distribution<int> distrib(-4, 4);
        // //     std::uniform_int_distribution<int> distrib2(-4, 4);
        // //
        // //     // 3. Генерация и вывод случайного числа
        // //     int randomNumber = distrib(gen);
        // //     int randomNumber2 = distrib2(gen);
        // //
        // //     auto cubeEntity_ = entityManager.createEntity();
        // //     entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity_, cubeMesh->getId(), myMaterial->getId());
        // //     entityManager.addComponent<Gameplay::Position>(cubeEntity_, 2, 0, 0);
        // //     entityManager.addComponent<Gameplay::Rotation>(cubeEntity_, 0, 0, 0, 1);
        // //     entityManager.addComponent<Gameplay::CircularMotion>(cubeEntity_, randomNumber, randomNumber2, 0, true);
        // //     entityManager.addComponent<Gameplay::AngularVelocity>(cubeEntity_, 2, 2, 2);
        // //     entityManager.addComponent<Gameplay::ScreenPosition>(cubeEntity_, 0, 0);
        // // }
        //
        // auto cameraEntity = entityManager.createEntity();
        // // Матрица перспективной проекции
        // int screenWidth = 1280;
        // int screenHeight = 720;
        // glm::mat4 perspectiveProjection = glm::perspective(glm::radians(45.0f),
        //                                              (float) screenWidth / (float) screenHeight, 0.1f, 100.0f);
        //
        // Camera camera = entityManager.addComponent<ECS::Camera>(cameraEntity, 45, 0.1f, 100.0f);
        // entityManager.addComponent<ECS::WorldCamera>(cameraEntity);
        // auto cameraPosition = entityManager.addComponent<Gameplay::Position>(cameraEntity, 0, 5, 30);
        // entityManager.addComponent<Gameplay::Rotation>(cameraEntity, 0, 0, 0, 1);
        // auto& cameraCircularMotion = entityManager.addComponent<Gameplay::CircularMotion>(cameraEntity, 0, 5, 0, true);
        // cameraCircularMotion.center = Math::vec3(0, 5, 0);
        // cameraCircularMotion.axis = Math::vec3(0, 1, 0);
        // cameraCircularMotion.radius = 25;
        // cameraCircularMotion.speed = 0.25;
        // auto& circularMotionProcessComponent = entityManager.addComponent<Gameplay::CircularMotionProcessComponent>(cameraEntity);
        // // circularMotionProcessComponent.initialVector = cameraPosition.getPosition() - cameraCircularMotion.center;
        //
        //
        // DEBUG::Log(m_world->getSystemManager()->getRootGroup()->HierarchyToString());
        //
        // auto uiEntity = entityManager.createEntity();
        // entityManager.addComponent<UIRenderable>(uiEntity,
        //                                        AssetGUID::FromPath("/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/meshes/Cube/Cube_BaseColor.png"),
        //                                          Math::vec2(0.5f, 0.5f),
        //                                          Math::vec2(1.0f, 1.0f),
        //                                          Math::vec4(1.0f, 1.0f, 1.0f, 0.5f),
        //                                          0.9f
        // );

        DEBUG::Log("7-2 OK");

        onRun();

        m_gameLoopSystem->Run(onUpdate);
    }

private:
};
