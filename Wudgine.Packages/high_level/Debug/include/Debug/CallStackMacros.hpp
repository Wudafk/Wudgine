#pragma once


#if defined(W_DEBUG_BUILD) && W_DEBUG_BUILD == 1
#include <iostream>

#define CALLSTACK_CAT(a, b) a##b
#define CALLSTACK_JOIN(a, b) CALLSTACK_CAT(a, b)
#define CallStackGuard() Debug::CallStackManager::Guard MESSAGE_JOIN(_guard_, __COUNTER__)(__FILE__, __LINE__, __PRETTY_FUNCTION__);

#define STACK_TRACE_GUARD() CallStackGuard();
#define BEGIN_STACK_TRACE_GUARD() Debug::CallStackManager::getStack().Add(__FILE__, __LINE__, __PRETTY_FUNCTION__)
#define CURRENT_STACK_TRACE_GUARD() Debug::CallStackManager::getStack()
//#define WTG(call) \
//do { \
//Debug::CallStackManager::Guard guard(__FILE__, __LINE__, #call); \
//call; \
//} while(0)


#define WTG_EXPR(call) \
    ([&]() -> decltype(auto) { \
        Debug::CallStackManager::Guard guard(__FILE__, __LINE__, #call); \
        return (call); \
    })()

#define _W_0() STACK_TRACE_GUARD()
#define _W_1(call) WTG_EXPR(call)

//====================================

#else
#define STACK_TRACE_GUARD()
#define BEGIN_STACK_TRACE_GUARD()
#define CURRENT_STACK_TRACE_GUARD()
#define WTG(call) call

#define WTG_EXPR(call) (call)

#define _W_0()
#define _W_1(call) WTG_EXPR(call)

#endif


#define CAT(a, b) a##b
#define EXPAND(x) x
#define JOIN(a, b) EXPAND(CAT(a, b))

// 🔍 Надёжная проверка наличия аргументов
#define HAS_ARGS_IMPL(_0, _1, N, ...) N
#define HAS_ARGS(...) EXPAND(HAS_ARGS_IMPL(0, ##__VA_ARGS__, 1, 0))

// 🧠 Выбор макроса
#define W_SELECT_MACRO(...) JOIN(_W_, HAS_ARGS(__VA_ARGS__))

// 📣 Главный макрос
#define _w(...) EXPAND(W_SELECT_MACRO(__VA_ARGS__))(__VA_ARGS__)
