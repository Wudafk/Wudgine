#pragma once

#include <vector>

#include "Ultralight/JavaScript.h"

std::string ConvertJSString(JSStringRef jsString) {
    if (jsString == nullptr) {
        return "";
    }

    // 1. Определяем необходимый размер буфера UTF-8.
    // JSStringGetMaximumUTF8CStringSize возвращает размер, включая нулевой терминатор.
    size_t max_size = JSStringGetMaximumUTF8CStringSize(jsString);

    // 2. Создаем буфер для хранения данных UTF-8.
    // Используем std::vector для безопасного управления памятью и автоматической очистки.
    std::vector<char> buffer(max_size);

    // 3. Копируем строку в буфер UTF-8.
    // JSStringGetUTF8CString возвращает фактический размер (включая нулевой терминатор).
    // Если буфер мал, он обрежет строку и вернет 0.
    size_t actual_size = JSStringGetUTF8CString(jsString, buffer.data(), max_size);

    if (actual_size > 0) {
        // actual_size включает нулевой терминатор, поэтому создаем std::string
        // до actual_size - 1, чтобы избежать включения нулевого символа,
        // хотя std::string это и так обработает, но это более точное определение длины.
        // Более безопасно: просто передать указатель, полагаясь на нулевой терминатор.
        return std::string(buffer.data());
    }

    // В случае ошибки или если строка пуста
    return "";
}

// Вспомогательная функция для чтения JS-массива строк
std::vector<std::string> ReadJSStringArray(JSContextRef ctx, JSObjectRef jsArray, JSValueRef *exception) {
    std::vector<std::string> result;

    // JS arrays are objects, so we check the 'length' property
    JSStringRef lengthProp = JSStringCreateWithUTF8CString("length");
    JSValueRef lengthValue = JSObjectGetProperty(ctx, jsArray, lengthProp, exception);
    JSStringRelease(lengthProp);

    if (JSValueIsNumber(ctx, lengthValue)) {
        size_t length = (size_t) JSValueToNumber(ctx, lengthValue, exception);

        for (unsigned int i = 0; i < length; ++i) {
            // JSObjectGetPropertyAtIndex используется для доступа к элементам массива
            JSValueRef elementValue = JSObjectGetPropertyAtIndex(ctx, jsArray, i, exception);

            if (JSValueIsString(ctx, elementValue)) {
                JSStringRef jsString = JSValueToStringCopy(ctx, elementValue, exception);
                result.push_back(ConvertJSString(jsString));
                JSStringRelease(jsString);
            }
        }
    }
    return result;
}

// Вспомогательная функция для чтения строкового свойства
std::string ReadJSStringProperty(JSContextRef ctx, JSObjectRef jsObject, const char *propertyName,
                                 JSValueRef *exception) {
    JSStringRef propName = JSStringCreateWithUTF8CString(propertyName);
    JSValueRef propValue = JSObjectGetProperty(ctx, jsObject, propName, exception);
    JSStringRelease(propName);
        DEBUG::Info("pre qwe result = ");

    if (JSValueIsString(ctx, propValue)) {
        JSStringRef jsString = JSValueToStringCopy(ctx, propValue, exception);
        std::string result = ConvertJSString(jsString);
        DEBUG::Info("qwe result = " + result);
        JSStringRelease(jsString);
        return result;
    }
    return ""; // Возвращаем пустую строку, если свойство не найдено или не строка
}

// Вспомогательная функция для чтения объекта-свойства
JSObjectRef ReadJSObjectProperty(JSContextRef ctx, JSObjectRef jsObject, const char *propertyName,
                                 JSValueRef *exception) {
    JSStringRef propName = JSStringCreateWithUTF8CString(propertyName);
    JSValueRef propValue = JSObjectGetProperty(ctx, jsObject, propName, exception);
    JSStringRelease(propName);

    if (JSValueIsObject(ctx, propValue)) {
        return JSValueToObject(ctx, propValue, exception);
    }
    return nullptr; // Объект не найден
}