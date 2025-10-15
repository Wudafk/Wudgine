#pragma once
#include <iostream>

#include "JSHelper.hpp"
#include "JSSystemConfigData.hpp"
#include "JSSystemConfigParser.hpp"
#include "Ultralight/JavaScript.h"


// Статическая функция-колбэк, соответствующая C API
JSValueRef AddSystem_JS(
    JSContextRef ctx,
    JSObjectRef function,
    JSObjectRef thisObject,
    size_t argumentCount,
    const JSValueRef arguments[],
    JSValueRef *exception
) {
    if (argumentCount >= 3) {
        // 1. Получаем первый аргумент: systemInstance (JSObjectRef)
        JSObjectRef systemInstanceRef = JSValueToObject(ctx, arguments[0], exception);

        // 2. Получаем второй аргумент: systemFullName (string)
        std::string systemFullName;
        if (JSValueIsString(ctx, arguments[1])) {
            JSStringRef jsString = JSValueToStringCopy(ctx, arguments[1], exception);
            // Преобразование JSStringRef в std::string (нужна вспомогательная функция)
            systemFullName = ConvertJSString(jsString);
            JSStringRelease(jsString);
        }

        // 3. Получаем третий аргумент: jsonDependencies (string)
        // 1. Получаем третий аргумент: объект dependencies
        JSValueRef dependenciesRef = arguments[2];
        if (!JSValueIsObject(ctx, dependenciesRef)) {
            return JSValueMakeUndefined(ctx);
        }
        JSObjectRef dependenciesObject = JSValueToObject(ctx, dependenciesRef, exception);

        JSSystemConfigData config = JSSystemConfigParser::Parse(ctx, dependenciesObject, exception);


        DEBUG::Log("OKEY MAN config.ToString = " + config.ToString());
        // 4. Вызов вашей основной логики (например, метод SystemManager)
        // SystemManager::GetInstance().AddSystem(systemInstanceRef, systemFullName, jsonDependencies);
        // std::cout << "C++ Received AddSystem call for: " << systemFullName
        //         << " with JSON: " << jsonDependencies << std::endl;
    }

    // Возвращаем undefined
    return JSValueMakeUndefined(ctx);
}