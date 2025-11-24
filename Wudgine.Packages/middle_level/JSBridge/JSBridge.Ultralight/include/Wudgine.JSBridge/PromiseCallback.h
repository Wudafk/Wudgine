#pragma once

#include <JavaScriptCore/JSObjectRef.h>
#include <stdexcept>

// Структура для хранения и защиты функций Promise и Progress
struct PromiseCallback {
    JSContextRef context;
    JSObjectRef resolve_func;
    JSObjectRef reject_func;
    JSObjectRef progress_func;

    PromiseCallback(JSContextRef ctx, JSValueRef resolve, JSValueRef reject, JSValueRef progress)
        : context(ctx), resolve_func((JSObjectRef)resolve), reject_func((JSObjectRef)reject), progress_func((JSObjectRef)progress) {

        // !!! Критически важно: Защищаем все JS-объекты от сборщика мусора !!!
        if (!JSObjectIsFunction(context, resolve_func) ||
            !JSObjectIsFunction(context, reject_func) ||
            !JSObjectIsFunction(context, progress_func)) {

            // Если переданные значения не являются функциями, бросаем исключение
            throw std::runtime_error("Invalid JS function references passed to PromiseCallback.");
            }

        JSValueProtect(context, resolve_func);
        JSValueProtect(context, reject_func);
        JSValueProtect(context, progress_func);
    }

    ~PromiseCallback() {
        // !!! Снимаем защиту при удалении объекта !!!
        JSValueUnprotect(context, resolve_func);
        JSValueUnprotect(context, reject_func);
        JSValueUnprotect(context, progress_func);
    }
};