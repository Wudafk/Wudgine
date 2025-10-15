
#include "FramePushTask.hpp"
#include "FramePusher.hpp"

void FramePushTask::Execute() {
    pusher_->PushNextFrame();
}