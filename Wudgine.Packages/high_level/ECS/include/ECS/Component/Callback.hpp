#pragma once

#include <iostream>

struct Callback {
    template<typename T>
    void operator()() const {
        std::cout << "Callback: Registered component: " << typeid(T).name() << std::endl;
    }
};