#pragma once

#include <iostream>
#include <__ostream/basic_ostream.h>

struct Callback3 {
    template<typename T>
    void operator()() const {
        std::cout << "3 qweqwe ww Callback: Registered component: " << typeid(T).name() << std::endl;
    }
};
