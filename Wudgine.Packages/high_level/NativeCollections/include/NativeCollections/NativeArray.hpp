#pragma once

#include <cstdint>
#include <memory>
#include <stdexcept>

namespace Jobs {

    // Класс для управления нативной памятью
    template<typename T>
    class NativeArray {
    public:
        // Конструктор, выделяющий память
        NativeArray(int p_size) : _data(nullptr), _size(p_size), _resourceId(s_nextResourceId++) {
            if (p_size > 0) {
                _data = new T[p_size];
            }
        }

        // Запрещаем копирование, разрешаем перемещение
        NativeArray(const NativeArray&) = delete;
        NativeArray& operator=(const NativeArray&) = delete;

        NativeArray(NativeArray&& p_other) noexcept : _data(p_other._data), _size(p_other._size) {
            p_other._data = nullptr;
            p_other._size = 0;
        }

        NativeArray& operator=(NativeArray&& p_other) noexcept {
            if (this != &p_other) {
                delete[] _data;
                _data = p_other._data;
                _size = p_other._size;
                p_other._data = nullptr;
                p_other._size = 0;
            }
            return *this;
        }

        // Деструктор, освобождающий память
        ~NativeArray() {
            delete[] _data;
        }

        // Операторы доступа
        T& operator[](int p_index) {
            if (p_index < 0 || p_index >= _size) {
                throw std::out_of_range("Index out of bounds");
            }
            return _data[p_index];
        }

        const T& operator[](int p_index) const {
            if (p_index < 0 || p_index >= _size) {
                throw std::out_of_range("Index out of bounds");
            }
            return _data[p_index];
        }

        int getSize() const { return _size; }

    private:
        T* _data;
        int _size;
        uint64_t _resourceId;
        static uint64_t s_nextResourceId;
    };

    template<typename T>
    uint64_t NativeArray<T>::s_nextResourceId = 1;

}