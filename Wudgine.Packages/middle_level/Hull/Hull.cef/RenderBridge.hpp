#pragma once

#include "include/cef_client.h"
#include "include/cef_render_process_handler.h"
//#include "Debug/Debug.hpp"

#include "include/cef_client.h"
#include "include/cef_render_process_handler.h"
#include "include/cef_v8.h"
class MyArrayBufferReleaseCallback : public CefV8ArrayBufferReleaseCallback {
public:
    explicit MyArrayBufferReleaseCallback(uint8_t* buffer) : m_buffer(buffer) {}

    // Деструктор ничего не делает, так как память освобождается в колбэке.
    ~MyArrayBufferReleaseCallback() override = default;

    // ✅ Правильный метод для переопределения
    void ReleaseBuffer(void* buffer) override {
        if (m_buffer) {
            // Используем free, так как память была выделена через malloc
            free(m_buffer);
            m_buffer = nullptr;
        }
        // CEF сам управляет временем жизни этого объекта.
        // Поэтому "delete this;" не требуется. Он будет удален, когда
        // счетчик ссылок достигнет нуля.
    }

private:
    uint8_t* m_buffer;
IMPLEMENT_REFCOUNTING(MyArrayBufferReleaseCallback);
};

template<typename T>
class RenderBridge {
public:
//    RenderBridge(const T* data, size_t count)
//            : data_(reinterpret_cast<const uint8_t*>(data)), size_(sizeof(T) * count) {}

    RenderBridge(const T* data, size_t count) {
        size_ = sizeof(T) * count;
        if (size_ > 0) {
            // ✅ Выделяем память и копируем данные
            data_ = static_cast<uint8_t*>(malloc(size_));
            if (data_) {
                memcpy(data_, data, size_);
            }
        } else {
            data_ = nullptr;
        }
    }

    // ✅ Теперь буфер освобождается здесь
    ~RenderBridge() {
        if (data_) {
            free(data_);
            data_ = nullptr;
        }
    }

    CefRefPtr<CefV8Value> ToArrayBuffer() const {
        return CefV8Value::CreateArrayBuffer(const_cast<void*>(reinterpret_cast<const void*>(data_)),
                                             size_,
                                             nullptr); // no release callback
    }

    bool CallJS(const std::string& funcName, CefRefPtr<CefFrame> frame, CefRefPtr<CefV8Context> context) const {
        LOG(INFO) << "1 CallJS";

        context->Enter();
        CefRefPtr<CefV8Value> global = context->GetGlobal();
        CefRefPtr<CefV8Value> func = global->GetValue(funcName);

        if (!func || !func->IsFunction()) {
            context->Exit();
            return false;
        }
        LOG(INFO) << "2 CallJS";

        CefV8ValueList args;
        // ✅ Используем CefV8Value::CreateArrayBufferWithCopy
        CefRefPtr<CefV8Value> arrayBuffer = CefV8Value::CreateArrayBufferWithCopy(
                data_, size_
        );
        args.push_back(arrayBuffer);
        LOG(INFO) << "3 CallJS";

        CefRefPtr<CefV8Value> result = func->ExecuteFunction(nullptr, args);
        LOG(INFO) << "4 CallJS";

        context->Exit();
        LOG(INFO) << "5  CallJS";

        if (result && result->IsBool()) {
            LOG(INFO) << "6 CallJS";

            return result->GetBoolValue();
        }
        return false;
    }
private:
    uint8_t* data_;
    size_t size_;
};
