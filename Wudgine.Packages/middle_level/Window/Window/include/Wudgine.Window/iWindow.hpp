#pragma once
#include <memory>
#include <ECS/Entity/Entity.hpp>
#include <ECS/Entity/EntityManager.hpp>
#include <ECS/System/SystemManager.hpp>

namespace Wudgine::Window {

class iWindow {
public:
    virtual ~iWindow();

    virtual void Show();
    virtual void Hide();
    virtual void PollEvents();
    virtual bool ShouldClose();
    virtual void* GetNativeHandle();

    virtual void SetFocus(bool focused) = 0;

    virtual int GetWidth() = 0;
    virtual int GetHeight() = 0;

    virtual float getSystemDisplayScale() = 0;

    virtual void SetSystemManager(std::shared_ptr<ECS::SystemManager> p_systemManager) = 0;
    virtual void SetEntityManager(std::shared_ptr<ECS::EntityManager> p_entityManager) = 0;
    virtual void RegisterViewportEntity(ECS::Entity viewportEntity) = 0;
    virtual bool IsViewportRegistered(ECS::Entity entity) = 0;
protected:
    virtual void* FindViewAtPoint(double xpos, double ypos, int& localX, int& localY) = 0;

#if defined(__APPLE__)
    void* m_app_;
    void* m_window_;
    void* m_nativeHandle;
#elif defined(_WIN32)
    void* m_app_;
    void* m_window_;
    void* m_nativeHandle;
#endif
};

}
