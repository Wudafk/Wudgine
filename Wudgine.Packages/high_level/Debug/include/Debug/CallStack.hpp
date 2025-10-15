#pragma once

#if defined(W_DEBUG_BUILD) && W_DEBUG_BUILD == 1
#include "CallStackDebug.hpp"
#else
#include "CallStackRelease.hpp"
#endif

#include "CallStackMacros.hpp"
