#include "include/cef_frame.h"
#include "FramePusher.hpp"
#include "FramePushTask.hpp"
#include "RenderBridge.hpp"
#include "include/cef_v8.h"



void FramePusher::PushNextFrame() {
    if (!frame_ || !frame_->IsValid()) return;

    auto context = frame_->GetV8Context();
    if (!context || !context->Enter()) return;

// Временный буфер
    EntityPosition entities[2] = {
            {1.0f, 2.0f, 3.0f, 42},
            {4.0f, 5.0f, 6.0f, 84}};
    size_t count = 2;

    RenderBridge<EntityPosition> bridge(entities, count);
    bridge.CallJS("updateEntities", frame_, context);

    context->Exit();

    // Schedule next frame
    CefPostDelayedTask(TID_RENDERER, new FramePushTask(this), 16);

}
