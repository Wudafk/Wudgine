#include "Wudgine.JSBridge/AsyncGit.h"
#include "Wudgine.JSBridge/TaskScheduler.h"
#include "Wudgine.JSBridge/PromiseCallback.h" // Наша новая структура
#include <iostream>
#include <thread>
#include <cstdio>
#include <stdexcept>
#include <JavaScriptCore/JSRetainPtr.h>
#include <AppCore/JSHelpers.h> // Для JSString, если вы используете AppCore
#include <Ultralight/String.h>
#include <Ultralight/RefPtr.h>
#include <algorithm> // Для std::remove
#include <fstream>
#include <ctime> // Для отметки времени
#include "Wudgine.Hub.CLI.API/API.hpp"

// Включаем безопасные обертки для POPEN/PCLOSE
#ifdef _WIN32
    #define POPEN _popen
    #define PCLOSE _pclose
#else
    #define POPEN popen
    #define PCLOSE pclose
#endif

using namespace ultralight;

namespace API {

    std::string CleanGitProgressLine(const std::string& chunk) {
        std::string cleaned = chunk;

        // 1. Находим последний символ возврата каретки ('\r').
        // Это начало самого свежего сообщения прогресса.
        size_t last_r = cleaned.find_last_of('\r');

        if (last_r != std::string::npos) {
            // Берем только часть строки после последнего \r
            cleaned = cleaned.substr(last_r + 1);
        }

        // 2. Удаляем все нулевые байты (Null characters)
        cleaned.erase(std::remove(cleaned.begin(), cleaned.end(), '\0'), cleaned.end());

        // 3. Удаляем символы конца строки (\n) и лишние пробелы с начала и конца

        // Удаляем \n с конца (если есть)
        if (!cleaned.empty() && cleaned.back() == '\n') {
            cleaned.pop_back();
        }

        // Обрезка пробелов (trim)
        size_t first = cleaned.find_first_not_of(" \t\r\n");
        if (std::string::npos == first) {
            return ""; // Строка пустая или состоит из пробелов
        }
        size_t last = cleaned.find_last_not_of(" \t\r\n");

        return cleaned.substr(first, (last - first + 1));
    }

    // Вспомогательная функция для вызова JS-функции
    void CallJSFunction(JSContextRef context, JSObjectRef func, JSValueRef arg) {
        JSValueRef exception = nullptr;
        JSValueRef args[] = { arg };

        // Вызываем функцию. thisObject = nullptr (глобальный объект)
        JSObjectCallAsFunction(context, func, JSContextGetGlobalObject(context), 1, args, &exception);

        if (exception) {
            // Здесь должна быть логика обработки исключения в JS
            std::cerr << "JS Call failed or threw an exception." << std::endl;
        }
    }

    // --- Логика асинхронного выполнения ---
    void RunGitCloneInThread(PromiseCallback* callback,
                             const std::string& git_url, const std::string& relativePath)
    {
        const size_t BUFFER_SIZE = 4096;

        // Имитация данных для теста, как в вашем коде
        // const std::string git_url2 = "https://github.com/Wudafk/impulse.git";
        const fs::path destination_path = EDITORS_DIR / relativePath;
        const std::string marker_path = destination_path / ".install_success";

        if (fs::exists(destination_path) && !fs::exists(marker_path)) {
            fs::remove_all(destination_path);
        }

        std::cout << "1 [ASD CHECK]: EDITORS_DIR = " << EDITORS_DIR << std::endl;
        std::cout << "2 [ASD CHECK]: relativePath = " << relativePath << std::endl;
        std::cout << "3 [ASD CHECK]: destination_path = " << destination_path << std::endl;

        std::string command = std::string("git clone --progress ") + git_url + " " + destination_path.string() + " 2>&1";
        std::string full_output = "";

        // 1. Запускаем команду
        FILE* pipe = POPEN(command.c_str(), "r");

        if (!pipe) {
            // Ошибка: pipe не открылся. Вызываем reject.
            TaskScheduler::GetInstance().PostTask([callback] {
                std::string error_msg = "Failed to execute git command (popen error).";
                JSString js_error(error_msg.c_str());
                JSValueRef error_val = JSValueMakeString(callback->context, js_error);
                CallJSFunction(callback->context, callback->reject_func, error_val);
                delete callback; // Обязательно удаляем
            });
            return;
        }

        char buffer[BUFFER_SIZE];

        // 2. Читаем вывод и отправляем прогресс
        while (fgets(buffer, BUFFER_SIZE, pipe) != nullptr) {
            full_output += buffer;
            std::string chunk(buffer);

            // !!! КЛЮЧЕВОЕ ИЗМЕНЕНИЕ: Очистка строки !!!
            // std::string clean_chunk = CleanGitProgressLine(chunk);
            std::string clean_chunk = CleanGitProgressLine(chunk);

            // std::cout << "chunk = " << std::endl;
            // std::cout << chunk << std::endl;

            // PostTask для обновления прогресса (захватываем только нужные переменные)
            // !!! chunk нужно скопировать для потокобезопасности !!!
            TaskScheduler::GetInstance().PostTask([callback, clean_chunk_copy = clean_chunk] {
                // std::cout << "chunk_copy./. = " << std::endl;

                // 1. Очистка от нулевых байтов:
                // std::string clean_chunk = chunk_copy;
                // clean_chunk.erase(std::remove(clean_chunk.begin(), clean_chunk.end(), '\0'), clean_chunk.end());
                // std::cout << clean_chunk << std::endl;

                // 2. Создание JSStringRef из чистого буфера (используем чистый JSC API для надежности)
                JSStringRef chunk_js_ref = JSStringCreateWithUTF8CString(clean_chunk_copy.c_str());

                // JSRetainPtr<JSStringRef> msg = adopt(
    // JSStringCreateWithUTF8CString(chunk_copy.c_str()));


                // 3. Создаем JSValueRef
                // JSValueRef chunk_val = JSValueMakeString(callback->context, chunk_js_ref);

                // const JSValueRef args[] = { JSValueMakeString(callback->context, msg.get()) };
                const JSValueRef args[] = { JSValueMakeString(callback->context, chunk_js_ref) };

                size_t num_args = sizeof(args) / sizeof(JSValueRef*);

                JSValueRef exception = 0;

                // Вызываем функцию прогресса
                JSObjectCallAsFunction(callback->context, callback->progress_func, 0, num_args, args, &exception);
            });

            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }

        int return_code = PCLOSE(pipe);

        // 3. PostTask для resolve/reject
        TaskScheduler::GetInstance().PostTask([marker_path, callback, return_code, full_output] {
            if (return_code == 0) {
                // ===============================================

                // Используем std::ofstream для создания файла
                std::ofstream marker_file(marker_path);

                if (marker_file.is_open()) {
                    // Записываем простую отметку времени внутрь файла
                    marker_file << "Installation successful on " << std::to_string(std::time(nullptr));
                    marker_file.close();
                } else {
                    // Если не удалось создать маркер (например, из-за прав доступа),
                    // выводим ошибку, но Promise все равно разрешаем, т.к. клонирование прошло.
                    std::cerr << "Failed to create installation marker file: " << marker_path << std::endl;
                }
                // ===============================================

                // Успех: Вызываем resolve(full_output)
                JSString js_output(full_output.c_str());
                JSValueRef result_val = JSValueMakeString(callback->context, js_output);
                CallJSFunction(callback->context, callback->resolve_func, result_val);
            } else {
                // Ошибка: Вызываем reject(error_msg)
                std::string error_msg = "Git clone failed with exit code " + std::to_string(return_code) + ": " + full_output;
                JSString js_error(error_msg.c_str());
                JSValueRef error_val = JSValueMakeString(callback->context, js_error);
                CallJSFunction(callback->context, callback->reject_func, error_val);
            }

            delete callback; // Обязательно удаляем защитный объект после завершения Promise!
        });
    }


    JSValueRef DeleteEditor(JSContextRef context, JSObjectRef function,
                             JSObjectRef thisObject, size_t argumentCount,
                             const JSValueRef arguments[], JSValueRef* exception) {

        // 1. Извлекаем аргументы String
        JSStringRef editor_version_ref = JSValueToStringCopy(context, arguments[0], exception);

        String editor_version_ul = JSString(editor_version_ref);

        // Не забываем освобождать JSStringRef
        JSStringRelease(editor_version_ref);

        std::string editor_version_std = editor_version_ul.utf8().data();

        const fs::path destination_path = EDITORS_DIR / editor_version_std;

        if (fs::exists(destination_path)) {
            fs::remove_all(destination_path);
        }

        return JSValue();
    }
    // --- C++ колбэк: Принимает URL, Path, ProgressFunc, ResolveFunc, RejectFunc ---
    // (Обратите внимание: порядок аргументов изменен для удобства)
    JSValueRef StartGitClone(JSContextRef context, JSObjectRef function,
                             JSObjectRef thisObject, size_t argumentCount,
                             const JSValueRef arguments[], JSValueRef* exception)
    {
        // Ожидаем 5 аргументов: URL, Path, ProgressFunc, ResolveFunc, RejectFunc
        if (argumentCount < 5) {
            // Здесь можно вызвать JS exception, если нужно
            return JSValueMakeUndefined(context);
        }

        // 1. Извлекаем аргументы String
        JSStringRef js_url_ref = JSValueToStringCopy(context, arguments[0], exception);
        JSStringRef js_relative_ref = JSValueToStringCopy(context, arguments[1], exception);

        String git_url_ul = JSString(js_url_ref);
        String relative_path_ul = JSString(js_relative_ref);

        // Не забываем освобождать JSStringRef
        JSStringRelease(js_url_ref);
        JSStringRelease(js_relative_ref);

        // 2. Извлекаем функции Promise и Progress
        JSValueRef progress_func = arguments[2];
        JSValueRef resolve_func = arguments[3];
        JSValueRef reject_func = arguments[4];

        // 2.1. Создаём копии в std::string для передачи в поток.
        // .utf8() возвращает объект ultralight::String::UTF8View, который имеет .data()
        // Присвоение переменной std::string создаёт полную копию данных.
        std::string git_url_std = git_url_ul.utf8().data();
        std::string relative_path_std = relative_path_ul.utf8().data();

        PromiseCallback* callback = nullptr;
        try {
            // 3. Создаем и защищаем все три функции
            callback = new PromiseCallback(context, resolve_func, reject_func, progress_func);
        } catch (const std::exception& e) {
            // Обработка ошибки, если переданный JSValueRef не был функцией
            std::cerr << "Error creating PromiseCallback: " << e.what() << std::endl;
            // Здесь можно вызвать Reject, но это требует отдельного PostTask
            return JSValueMakeUndefined(context);
        }

        std::cout << "git_url_std qwe check git_url_std = " << git_url_std << std::endl;
        // 4. Запускаем асинхронную операцию в отдельном потоке
        std::thread(RunGitCloneInThread,
                    callback,
                    git_url_std,
                    relative_path_std
        ).detach();

        return JSValueMakeUndefined(context);
    }

    // --- Регистрация API ---
    void RegisterGitAPI(ultralight::RefPtr<ultralight::View> view) {
        RefPtr<JSContext> context = view->LockJSContext();
        JSObjectRef global = JSContextGetGlobalObject(context->ctx());

        JSString func_name(String("startGitClone"));

        // Привязываем функцию
        JSObjectRef js_func = JSObjectMakeFunctionWithCallback(context->ctx(), func_name, StartGitClone);

        JSObjectSetProperty(context->ctx(), global, func_name, js_func, kJSPropertyAttributeNone, nullptr);


        JSString func_name2(String("deleteEditor"));

        // Привязываем функцию
        JSObjectRef js_func2 = JSObjectMakeFunctionWithCallback(context->ctx(), func_name2, DeleteEditor);

        JSObjectSetProperty(context->ctx(), global, func_name2, js_func2, kJSPropertyAttributeNone, nullptr);

    }
}