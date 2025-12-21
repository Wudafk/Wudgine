#include <iostream>
#include <AppCore/JSHelpers.h>
#include <Wudgine.Graphics/components/ViewportWebViewTarget.hpp>
#include <Wudgine.Graphics/components/WebView.hpp>

#include "Wudgine.Graphics/systems/WebViewSystem.hpp"
#include "include/systems/CameraSystem.hpp"
#include "include/systems/SpinSystem.hpp"
#include "include/systems/CircularMotionSystem.hpp"

#include "Debug/Debug.hpp"
#include "Wudgine.Graphics/components/Viewport.hpp"
#include "Wudgine.Graphics/components/ViewportCameraTarget.hpp"
#include "Wudgine.Runtime/WudgineRuntime.hpp"
#include "Wudgine.Hull/WudgineHull.hpp"
#include "Wudgine.JSBridge/JSBridge.hpp"

#include "Wudgine.Hub.CLI.API/API.hpp"

ultralight::JSValue ConvertStringsToJS(const std::vector<std::string> &cpp_strings) {
    // 1. Создаем вектор строк для примера
    // std::vector<std::string> cpp_strings = {"строка 1", "строка 2", "еще одна строка"};

    // 2. Создаем JSArray
    ultralight::JSArray js_array = ultralight::JSArray();

    // 3. Заполняем JSArray строками
    for (const auto &str: cpp_strings) {
        // Каждая C++ строка должна быть преобразована в JSValue
        ultralight::JSString js_string(str.c_str());
        ultralight::JSValue js_value = ultralight::JSValue(js_string);
        js_array.push(js_value);
    }

    // 4. Возвращаем JSArray, который неявно преобразуется в JSValue
    return ultralight::JSValue(js_array);
}

int main(int argc, char *argv[]) {
    std::cout << "Hello World 2!" << std::endl;
    return Wudgine::Hull::WudgineHull::Run([](Entity mainAppWebViewEntity) {
        DEBUG::Info("0 hah this my log");
        auto diContainer = WudgineRuntime::GetDIContainer();
        DEBUG::Info("1 hah this my log");

        auto meshManager = _w(diContainer->get<iMeshManager>());
        DEBUG::Info("2 hah this my log");

        auto materialManager = _w(diContainer->get<iMaterialManager>());
        DEBUG::Info("3 hah this my log");

        auto assetRegistryPtr = diContainer->get<AssetRegistry>();
        DEBUG::Info("4 hah this my log");

        auto &assetRegistry = *assetRegistryPtr;
        DEBUG::Info("4-1 hah this my log");

        auto appWorld = WudgineRuntime::GetAppWorld();
        DEBUG::Info("4-2 hah this my log");

        auto &systemManager = *appWorld->getSystemManager();
        DEBUG::Info("5 hah this my log");

        auto cubeMaterial = _w(
            (assetRegistry.GetOrLoad<Wudgine::Asset::Material::MaterialAsset>(
                    "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/materials/base.mat"
                )
            ));
        auto cubeMesh = assetRegistry.GetOrLoad<Wudgine::Asset::Mesh::MeshAsset>(
            "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/meshes/Cube/Cube.gltf");

        DEBUG::Info("6 hah this my log");

        // TODO: подготовку материалов и мешей надо вынести, здесь быть не должно
        materialManager->PrepareMaterial(cubeMaterial);
        DEBUG::Info("7 hah this my log");

        meshManager->PrepareMesh(cubeMesh);
        DEBUG::Info("8 hah this my log");

        // ===

        auto &entityManager = *appWorld->getEntityManager();

        auto cubeEntity = entityManager.createEntity();
        entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity, cubeMesh->getId(), cubeMaterial->getId());
        entityManager.addComponent<Gameplay::Position>(cubeEntity, -2, 0, 0);
        entityManager.addComponent<Gameplay::Rotation>(cubeEntity, 0, 0, 0, 1);
        entityManager.addComponent<Gameplay::CircularMotion>(cubeEntity, 0, 0, 0, false, 9, 3, 0, 0, 1);
        entityManager.addComponent<Gameplay::CircularMotionProcessComponent>(cubeEntity);
        entityManager.addComponent<Gameplay::AngularVelocity>(cubeEntity, -2, 2, 2);
        entityManager.addComponent<Gameplay::ScreenPosition>(cubeEntity, 0, 0);

        auto cubeEntity2 = entityManager.createEntity();
        entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity2, cubeMesh->getId(), cubeMaterial->getId());
        entityManager.addComponent<Gameplay::Position>(cubeEntity2, 2, 0, 0);
        entityManager.addComponent<Gameplay::Rotation>(cubeEntity2, 0, 0, 0, 1);
        entityManager.addComponent<Gameplay::CircularMotion>(cubeEntity2, 0, 0, 0, false, 9, 3, 1, 0, 0);
        entityManager.addComponent<Gameplay::CircularMotionProcessComponent>(cubeEntity2);
        entityManager.addComponent<Gameplay::AngularVelocity>(cubeEntity2, 2, 2, 2);
        entityManager.addComponent<Gameplay::ScreenPosition>(cubeEntity2, 0, 0);

        auto cubeEntity3 = entityManager.createEntity();
        entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity3, cubeMesh->getId(), cubeMaterial->getId());
        entityManager.addComponent<Gameplay::Position>(cubeEntity3, 2, 0, 0);
        entityManager.addComponent<Gameplay::Rotation>(cubeEntity3, 0, 0, 0, 1);
        entityManager.addComponent<Gameplay::CircularMotion>(cubeEntity3, 0, 0, 0, false, 9, 3, 0, 1, 0);
        entityManager.addComponent<Gameplay::CircularMotionProcessComponent>(cubeEntity3);
        entityManager.addComponent<Gameplay::AngularVelocity>(cubeEntity3, 2, 2, 2);
        entityManager.addComponent<Gameplay::ScreenPosition>(cubeEntity3, 0, 0);

        //===

        auto cubeEntity_1 = entityManager.createEntity();
        entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity_1, cubeMesh->getId(), cubeMaterial->getId());
        entityManager.addComponent<Gameplay::Position>(cubeEntity_1, 10, 0, 10);
        entityManager.addComponent<Gameplay::Rotation>(cubeEntity_1, 0, 0, 0, 1);

        auto cubeEntity_2 = entityManager.createEntity();
        entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity_2, cubeMesh->getId(), cubeMaterial->getId());
        entityManager.addComponent<Gameplay::Position>(cubeEntity_2, -10, 0, 10);
        entityManager.addComponent<Gameplay::Rotation>(cubeEntity_2, 0, 0, 0, 1);

        auto cubeEntity_3 = entityManager.createEntity();
        entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity_3, cubeMesh->getId(), cubeMaterial->getId());
        entityManager.addComponent<Gameplay::Position>(cubeEntity_3, -10, 0, -10);
        entityManager.addComponent<Gameplay::Rotation>(cubeEntity_3, 0, 0, 0, 1);

        auto cubeEntity_4 = entityManager.createEntity();
        entityManager.addComponent<Gameplay::MeshRenderer>(cubeEntity_4, cubeMesh->getId(), cubeMaterial->getId());
        entityManager.addComponent<Gameplay::Position>(cubeEntity_4, 10, 0, -10);
        entityManager.addComponent<Gameplay::Rotation>(cubeEntity_4, 0, 0, 0, 1);
        //===

        //=== camera ===
        auto cameraEntity = entityManager.createEntity();

        Camera camera = entityManager.addComponent<ECS::Camera>(cameraEntity, 45, 0.1f, 100.0f);
        entityManager.addComponent<ECS::WorldCamera>(cameraEntity);
        auto cameraPosition = entityManager.addComponent<Gameplay::Position>(cameraEntity, 0, 5, 30);
        entityManager.addComponent<Gameplay::Rotation>(cameraEntity, 0, 0, 0, 1);
        auto &cameraCircularMotion = entityManager.addComponent<Gameplay::CircularMotion>(cameraEntity, 0, 5, 0, true);
        cameraCircularMotion.center = Math::vec3(0, 5, 0);
        cameraCircularMotion.axis = Math::vec3(0, 1, 0);
        cameraCircularMotion.radius = 25;
        cameraCircularMotion.speed = 0.25;
        auto &circularMotionProcessComponent = entityManager.addComponent<Gameplay::CircularMotionProcessComponent>(
            cameraEntity);

        // Viewports
        // Viewport 1

        // auto appViewportEntity = entityManager.createEntity();
        // auto viewport = entityManager.addComponent<Wudgine::Graphics::Viewport>(appViewportEntity, 0, 0, 1, 1);
        // entityManager.addComponent<Wudgine::Graphics::ViewportCameraTarget>(appViewportEntity, cameraEntity);
        //
        //     auto mainWebViewEntity = entityManager.createEntity();
        //     auto& webView = entityManager.addComponent<Wudgine::Graphics::WebView>(mainWebViewEntity, "https://google.com");
        //
        //
        //     // Viewport 2
        //
        //     auto appViewportEntity2 = entityManager.createEntity();
        //     auto& viewport2 = entityManager.addComponent<Wudgine::Graphics::Viewport>(appViewportEntity2, 0.25, 0.25, 0.5, .5);
        //     viewport2.zIndex = 1;
        //     entityManager.addComponent<Wudgine::Graphics::ViewportCameraTarget>(appViewportEntity2, cameraEntity);
        //     entityManager.addComponent<Wudgine::Graphics::ViewportWebViewTarget>(appViewportEntity2, mainWebViewEntity);

        // {
            Entity appViewportEntity = entityManager.createEntity();
            auto &viewport2 = entityManager.addComponent<Wudgine::Graphics::Viewport>(
                appViewportEntity, 0.25, 0.25, 0.5, .5);
            viewport2.zIndex = 1;

            auto mainWebViewEntity = entityManager.createEntity();
        entityManager.addComponent<Wudgine::Graphics::WebView>(mainWebViewEntity, "https://yandex.ru");
            // entityManager.addComponent<Wudgine::Graphics::WebView>(mainWebViewEntity, "http://localhost:3000");

            entityManager.addComponent<Wudgine::Graphics::ViewportCameraTarget>(
                appViewportEntity, cameraEntity);
            entityManager.addComponent<Wudgine::Graphics::ViewportWebViewTarget>(
                appViewportEntity, mainWebViewEntity);

            auto webViewSystem = appWorld->systemManager->getSystem<Wudgine::Graphics::WebViewSystem>();
            auto webViewImpl = webViewSystem->GetImpl(mainAppWebViewEntity, appWorld->entityManager);
            auto jsBridge = webViewImpl->GetJSBridge();

        // }

        //===


        //===

        // systemManager.RegisterSystem<Wudgine::Graphics::WebViewSystem>();
        systemManager.RegisterSystem<Wudgine::Graphics::CameraSystem>();
        systemManager.RegisterSystem<Wudgine::Graphics::SpinSystem>();
        systemManager.RegisterSystem<Wudgine::Graphics::CircularMotionSystem>();
        systemManager.SetupGroups();
        //===
        DEBUG::Log(appWorld->getSystemManager()->getRootGroup()->HierarchyToString());


        /*
        ultralight::JSObject projectJSObject = ultralight::JSObject();

        projectJSObject["CreateProject"] = ultralight::JSCallback(
            [](const ultralight::JSObject &thisObject, const ultralight::JSArgs &args) {
                std::cout << "OnClicked by CreateProject button. Called in C++ code." << std::endl;
                // JSValueRef exception = nullptr;
                //
                // // 2. Получаем второй аргумент: systemFullName (string)
                // std::string id;
                // if (JSValueIsString(context->ctx(), args[0])) {
                //     JSStringRef jsString = JSValueToStringCopy(context->ctx(), args[0], &exception);
                //     // Преобразование JSStringRef в std::string (нужна вспомогательная функция)
                //     id = ConvertJSString(jsString);
                //     JSStringRelease(jsString);
                // }
                // std::string url;
                // if (JSValueIsString(context->ctx(), args[1])) {
                //     JSStringRef jsString = JSValueToStringCopy(context->ctx(), args[1], &exception);
                //     // Преобразование JSStringRef в std::string (нужна вспомогательная функция)
                //     url = ConvertJSString(jsString);
                //     JSStringRelease(jsString);
                // }
                //
                // OpenPlugin(view, id, url);
            }
        );
        Wudgine::JSBridge::jsBridgeSingleton->jsGlobal["App"] = ultralight::JSValue(projectJSObject);
        */
        // ultralight::JSObject projectJSObject = ultralight::JSObject();

        std::cout << "Last CHECK!!: (2)" << std::endl;

        _w();
        // auto jsBridge = Wu::DI::DIContainer::GetShared()->get<Wudgine::JSBridge::JSBridge>();

        // auto webViewSystem = systemManager.getSystem<Wudgine::Graphics::WebViewSystem>();
        std::cout << "Last CHECK!!: (2-1)" << std::endl;

        // auto* webViewImpl = webViewSystem->GetImpl(mainWebViewEntity, appWorld->getEntityManager());
        // std::cout << "Last CHECK!!: (2-2)" << std::endl;
        //
        // auto jsBridge = webViewImpl->GetJSBridge();
        // std::cout << "Last CHECK!!: (2-3)" << std::endl;
        //
        jsBridge->SetAppJsObject([jsBridge](auto view) {
            JSObject global = JSGlobalObject();

            JSObject projectJSObject = JSObject();
            RefPtr<JSContext> context = view->LockJSContext();

            projectJSObject["CreateProject"] = ultralight::JSCallback(
                [view, context](const ultralight::JSObject &thisObject, const ultralight::JSArgs &args) {
                    std::cout << "OnClicked by CreateProject button. Called in C++ code." << std::endl;
                    Wudgine::Hub::CLI::API::CreateProject();

                    // JSValueRef exception = nullptr;
                    //
                    // // 2. Получаем второй аргумент: systemFullName (string)
                    // std::string id;
                    // if (JSValueIsString(context->ctx(), args[0])) {
                    //     JSStringRef jsString = JSValueToStringCopy(context->ctx(), args[0], &exception);
                    //     // Преобразование JSStringRef в std::string (нужна вспомогательная функция)
                    //     id = ConvertJSString(jsString);
                    //     JSStringRelease(jsString);
                    // }
                    // std::string url;
                    // if (JSValueIsString(context->ctx(), args[1])) {
                    //     JSStringRef jsString = JSValueToStringCopy(context->ctx(), args[1], &exception);
                    //     // Преобразование JSStringRef в std::string (нужна вспомогательная функция)
                    //     url = ConvertJSString(jsString);
                    //     JSStringRelease(jsString);
                    // }
                    //
                    // OpenPlugin(view, id, url);
                }
            );


            projectJSObject["GetDownloadableEditorVersions"] = ultralight::JSCallbackWithRetval(
                [view, context](const ultralight::JSObject &thisObject, const ultralight::JSArgs &args) {
                    std::cout << "OnClicked by CreateProject button. Called in C++ code." << std::endl;

                    // return JSValue();
                    auto qwe = ConvertStringsToJS(Wudgine::Hub::CLI::API::GetEditorList());
                    return qwe;
                    // JSValueRef exception = nullptr;
                    //
                    // // 2. Получаем второй аргумент: systemFullName (string)
                    // std::string id;
                    // if (JSValueIsString(context->ctx(), args[0])) {
                    //     JSStringRef jsString = JSValueToStringCopy(context->ctx(), args[0], &exception);
                    //     // Преобразование JSStringRef в std::string (нужна вспомогательная функция)
                    //     id = ConvertJSString(jsString);
                    //     JSStringRelease(jsString);
                    // }
                    // std::string url;
                    // if (JSValueIsString(context->ctx(), args[1])) {
                    //     JSStringRef jsString = JSValueToStringCopy(context->ctx(), args[1], &exception);
                    //     // Преобразование JSStringRef в std::string (нужна вспомогательная функция)
                    //     url = ConvertJSString(jsString);
                    //     JSStringRelease(jsString);
                    // }
                    //
                    // OpenPlugin(view, id, url);
                }
            );


            projectJSObject["GetEditorList"] = ultralight::JSCallbackWithRetval(
                [view, context](const ultralight::JSObject &thisObject, const ultralight::JSArgs &args) {
                    std::cout << "OnClicked by CreateProject button. Called in C++ code." << std::endl;

                    // return JSValue();
                    auto qwe = ConvertStringsToJS(Wudgine::Hub::CLI::API::GetEditorList());
                    return qwe;
                    // JSValueRef exception = nullptr;
                    //
                    // // 2. Получаем второй аргумент: systemFullName (string)
                    // std::string id;
                    // if (JSValueIsString(context->ctx(), args[0])) {
                    //     JSStringRef jsString = JSValueToStringCopy(context->ctx(), args[0], &exception);
                    //     // Преобразование JSStringRef в std::string (нужна вспомогательная функция)
                    //     id = ConvertJSString(jsString);
                    //     JSStringRelease(jsString);
                    // }
                    // std::string url;
                    // if (JSValueIsString(context->ctx(), args[1])) {
                    //     JSStringRef jsString = JSValueToStringCopy(context->ctx(), args[1], &exception);
                    //     // Преобразование JSStringRef в std::string (нужна вспомогательная функция)
                    //     url = ConvertJSString(jsString);
                    //     JSStringRelease(jsString);
                    // }
                    //
                    // OpenPlugin(view, id, url);
                }
            );

            global["ProjectApp"] = JSValue(projectJSObject);

            std::cout << "Last CHECK!!: (333)" << std::endl;
        });

        std::cout << "Last CHECK!!: (3123)" << std::endl;
    });
}
