#pragma once
#include "../../../../../../.wudgine/.third_party/ultralight/include/JavaScriptCore/JSContextRef.h"

class iJSComponentPointerSetter {
public:
    virtual ~iJSComponentPointerSetter() = default;

    virtual void setPointer(void* ptr) = 0;
};

class iBaseJSComponent {
    virtual ~iBaseJSComponent() = default;
};

template<typename TComponent>
class iJSComponent : public iBaseJSComponent, public iJSComponentPointerSetter {
private:
    // Указатель на компонент в хранилище entt
    TComponent *componentPtr;
public:
    explicit iJSComponent(TComponent *ptr) : iBaseJSComponent<TComponent>(ptr) {
    }
    void setPointer(void* ptr) override { componentPtr = static_cast<TComponent*>(ptr); }

    explicit iBaseJSComponent(TComponent *ptr) : componentPtr(ptr) {
    }

    void RegisterPositionWrapper(JSClassDefinition def) {
        // 1. Создание класса JS с геттерами/сеттерами (через Ultralight's Binding API)
        def.className = TComponent::id;

        OnRegisterPositionWrapper(def);
    }

    virtual void OnRegisterPositionWrapper(JSClassDefinition def) = 0;
};
