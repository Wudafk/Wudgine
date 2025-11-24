#pragma once

// Подключаем необходимые заголовочные файлы Ultralight и JSCore
// Эти заголовки определяют типы ultralight::View, JSContext, JSValueRef, и т.д.
#include <Ultralight/Ultralight.h>

namespace API {

    /**
     * @brief C++ колбэк для запуска асинхронного клонирования Git.
     * * Эта функция вызывается из JavaScript через window.startGitCloneSimplified(...).
     * Она принимает 5 аргументов из JS:
     * 1. git_url (String)
     * 2. destination_path (String)
     * 3. progress_func_name (String): Имя глобальной JS-функции для обновления прогресса (e.g., 'updateCloneProgress').
     * 4. resolve_func (JSObjectRef): Функция для успешного завершения Promise.
     * 5. reject_func (JSObjectRef): Функция для отклонения Promise при ошибке.
     * * @return JSValueRef - Всегда возвращает undefined, так как Promise управляется в JS.
     */
    JSValueRef StartGitCloneSimplified(JSContextRef context, JSObjectRef function,
                                       JSObjectRef thisObject, size_t argumentCount,
                                       const JSValueRef arguments[], JSValueRef* exception);

    /**
     * @brief Регистрирует C++ функцию StartGitCloneSimplified в глобальном объекте JS.
     * * Эта функция должна быть вызвана при инициализации вашего Ultralight View,
     * чтобы сделать C++ API доступным для JavaScript.
     * * @param view Указатель на текущий ultralight::View.
     */
    void RegisterGitAPI(ultralight::RefPtr<ultralight::View> view);

} // namespace API