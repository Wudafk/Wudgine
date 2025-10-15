#pragma once

#include "include/cef_task.h"
#include "include/cef_v8.h"

class FramePushTask : public CefTask {
public:
    explicit FramePushTask(class FramePusher* pusher) : pusher_(pusher) {}

    void Execute() override;

    IMPLEMENT_REFCOUNTING(class FramePushTask);

private:
    class FramePusher* pusher_;
};
