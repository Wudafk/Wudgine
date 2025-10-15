#pragma once

#include <any>

using DispatcherFunction = std::function<void(std::any& callback_ptr)>;
