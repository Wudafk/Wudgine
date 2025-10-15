#pragma once
#include "DebugDebug.hpp"

namespace Debug {
}

#include "MessageStreamType.hpp"
#include "Icons.hpp"


#if W_DEBUG_BUILD
#include "DebugDebug.hpp"
#else
#include "DebugRelease.hpp"
#endif

#include "DebugMacros.hpp"
