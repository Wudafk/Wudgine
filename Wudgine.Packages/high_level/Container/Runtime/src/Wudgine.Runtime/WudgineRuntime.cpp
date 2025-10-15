#include "Wudgine.Runtime/WudgineRuntime.hpp"
//
//RuntimeApp::~RuntimeApp() {}
//
//void RuntimeApp::Run(Window &window, CefRefPtr <CefBrowser> browser) {
//
//}

std::shared_ptr<WorldManager> WudgineRuntime::_worldManager = nullptr;
std::shared_ptr<World> WudgineRuntime::_appWorld = nullptr;
std::shared_ptr<WudgineContainerContext> WudgineRuntime::_containerContext = nullptr;

