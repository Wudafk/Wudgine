#pragma once

#include "JavaScriptCore/JSContextRef.h"
#include "JSSystemConfigData.hpp" // Включаем структуру данных

// Forward declarations для внешних вспомогательных функций (JSC API Helpers)
extern std::vector<std::string> ReadJSStringArray(JSContextRef ctx, JSObjectRef jsArray, JSValueRef *exception);
extern std::string ReadJSStringProperty(JSContextRef ctx, JSObjectRef jsObject, const char *propertyName, JSValueRef *exception);
extern JSObjectRef ReadJSObjectProperty(JSContextRef ctx, JSObjectRef jsObject, const char *propertyName, JSValueRef *exception);


class JSSystemConfigParser {
public:
    // Основной статический метод, который выполняет парсинг
    static JSSystemConfigData Parse(JSContextRef ctx, JSObjectRef jsDependenciesObject, JSValueRef *exception) {
        JSSystemConfigData config;

        // Вызов методов в логическом порядке
        ParseFps(ctx, jsDependenciesObject, exception, config);

        JSObjectRef filterObject = ReadJSObjectProperty(ctx, jsDependenciesObject, "Filter", exception);
        if (filterObject) {
            ParseFilter(ctx, filterObject, exception, config);
        }

        JSObjectRef sortingObject = ReadJSObjectProperty(ctx, jsDependenciesObject, "Sorting", exception);
        DEBUG::Info("1 hm what qwe result = ");

        if (sortingObject) {
            ParseSorting(ctx, sortingObject, exception, config);
        }

        return config;
    }

private:
    // Методы парсинга теперь принимают config по ссылке для заполнения
    static void ParseFps(JSContextRef ctx, JSObjectRef jsDependenciesObject, JSValueRef *exception, JSSystemConfigData& config) {
        JSStringRef fpsName = JSStringCreateWithUTF8CString("Fps");
        JSValueRef fpsValue = JSObjectGetProperty(ctx, jsDependenciesObject, fpsName, exception);
        JSStringRelease(fpsName);

        if (JSValueIsNumber(ctx, fpsValue)) {
            config.Fps = JSValueToNumber(ctx, fpsValue, exception);
        }
    }

    static void ParseFilter(JSContextRef ctx, JSObjectRef jsFilterObject, JSValueRef *exception, JSSystemConfigData& config) {

        // Лямбда-помощник для упрощения чтения массива
        auto parseArray = [&](const char* propName, std::vector<std::string>& target) {
            JSObjectRef array = ReadJSObjectProperty(ctx, jsFilterObject, propName, exception);
            if (array) {
                target = ReadJSStringArray(ctx, array, exception);
            }
        };

        parseArray("With", config.FilterWith);
        parseArray("Exclude", config.FilterExclude);
        parseArray("Any", config.FilterAny);
        parseArray("Tag", config.FilterTag);
    }

    static void ParseSorting(JSContextRef ctx, JSObjectRef jsSortingObject, JSValueRef *exception, JSSystemConfigData& config) {

        DEBUG::Info("hm what qwe result = ");
        // 1. UpdateInGroup (одна строка)
        config.UpdateInGroup = ReadJSStringProperty(ctx, jsSortingObject, "UpdateInGroup", exception);

        // 2. UpdateAfter (массив строк)
        JSObjectRef afterArray = ReadJSObjectProperty(ctx, jsSortingObject, "UpdateAfter", exception);
        if (afterArray) {
            config.UpdateAfter = ReadJSStringArray(ctx, afterArray, exception);
        }

        // 3. UpdateBefore (массив строк)
        JSObjectRef beforeArray = ReadJSObjectProperty(ctx, jsSortingObject, "UpdateBefore", exception);
        if (beforeArray) {
            config.UpdateBefore = ReadJSStringArray(ctx, beforeArray, exception);
        }
    }
};