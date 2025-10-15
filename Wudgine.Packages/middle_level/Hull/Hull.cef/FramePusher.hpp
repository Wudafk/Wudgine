#pragma once

#include "include/cef_frame.h"
#include "FramePushTask.hpp"
#include "RenderBridge.hpp"
#include "include/cef_v8.h"

#pragma pack(push, 1)

struct EntityPosition {
    float x;
    float y;
    float z;
    uint32_t id;
};
#pragma pack(pop)

class FramePusher {
public:
    FramePusher(CefRefPtr<CefFrame> frame)
            : frame_(frame) {}

    void Start() {
        PushNextFrame();
    }

    void PushNextFrame();
private:

    CefRefPtr<CefFrame> frame_;
};
