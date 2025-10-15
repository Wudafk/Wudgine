#pragma once

#include "CallStack.hpp"
#include <utility> // Для std::move
#include <sstream> // Для std::stringstream

#include <sstream> // Для std::stringstream
#include <iostream>
#include "Colors.hpp"
#include <assert.h>
#include <iostream>
#include <string>

namespace Debug {
#if defined(W_DEBUG_BUILD) && W_DEBUG_BUILD == 1
#define MESSAGE_CAT(a, b) a##b
#define MESSAGE_JOIN(a, b) MESSAGE_CAT(a, b)
#define MessageGuard() Debug::CallStackManager::Guard MESSAGE_JOIN(_guard_, __COUNTER__)(__FILE__, __LINE__, __PRETTY_FUNCTION__);

#define DEBUG MessageGuard(); Debug::MessageStream

#define DEBUG_FATAL_ERROR(msg, returnValue) MessageGuard(); Debug::MessageStream::FatalError(msg);
#else
#define DEBUG Debug::MessageStream

#define DEBUG_FATAL_ERROR(msg, returnValue) Debug::MessageStream::FatalError(msg); return returnValue;
#endif
}
