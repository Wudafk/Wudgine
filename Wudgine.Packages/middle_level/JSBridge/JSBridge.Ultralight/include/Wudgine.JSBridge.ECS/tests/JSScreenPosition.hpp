#pragma once
#include "../../../../../../.wudgine/.third_party/ultralight/include/JavaScriptCore/JSContextRef.h"
#include "Gameplay/components/ScreenPosition.hpp"
#include "Wudgine.JSBridge.ECS/Component/iJSComponent.hpp"

class JSScreenPosition : public iJSComponent<Gameplay::ScreenPosition> {
    // Геттер: вызывается, когда JS читает myObj.x
public:
    float getX() const {
        return componentPtr->x;
    }

    // Сеттер: вызывается, когда JS пишет myObj.x = 10.0
    void setX(float value) {
        componentPtr->x = value;
        // ⭐ ОПЦИОНАЛЬНО: Можно вызвать entt::registry::patch,
        // если нужно уведомить другие системы об изменении, но это добавит оверхед.
    }

    static JSValueRef GetX_JS(JSContextRef ctx, JSObjectRef object, JSStringRef propertyName, JSValueRef *exception) {
        // 1. Unwrap the C++ instance from the JS object
        // NOTE: Replace 'Ultralight::JSBinder::UnwrapObject' with your actual binding call
        JSScreenPosition *wrapper = static_cast<JSScreenPosition *>(
            JSObjectGetPrivate(object)
        );

        // 2. Call the actual C++ getter
        float x_value = wrapper->getX();

        // 3. Convert C++ float to JSValueRef
        return JSValueMakeNumber(ctx, x_value);
    }

    // Signature needed: bool (*setProperty)(JSContextRef ctx, JSObjectRef object, JSStringRef propertyName, JSValueRef value, JSValueRef* exception);

    static bool SetX_JS(JSContextRef ctx, JSObjectRef object, JSStringRef propertyName, JSValueRef value,
                        JSValueRef *exception) {
        JSScreenPosition *wrapper = static_cast<JSScreenPosition *>(
            JSObjectGetPrivate(object)
        );

        // 1. Convert JSValueRef to C++ float
        float new_x = JSValueToNumber(ctx, value, exception);

        // 2. Call the actual C++ setter
        wrapper->setX(new_x);

        return true; // Indicate success
    }

    // C++: В вашем коде инициализации JS-привязок
    void OnRegisterPositionWrapper(JSClassDefinition def) override {
        // Связываем JS 'x' с C++ getX/setX
        // 2. Определение свойств X и Y
        JSStaticValue values[] = {
            {
                "x", GetX_JS,
                SetX_JS, kJSPropertyAttributeNone
            },
        };
        def.staticValues = values;

        // ... создание и регистрация JSClassRef
    }
};
