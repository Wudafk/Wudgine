#pragma once

#include <entt/entt.hpp>
#include <memory>
#include <vector> // ✅ Добавляем для хранения данных буфера
#include <functional>

namespace ECS {
    // --------------------------------------------------------------------------
    // 1. Теги для типа и базовый класс
    // --------------------------------------------------------------------------

    class iBaseDynamicBuffer {};

    struct iBufferElementData {
        iBufferElementData() = default;
    };

    // --------------------------------------------------------------------------
    // 2. Компонент DynamicBuffer
    // --------------------------------------------------------------------------

    // Компонент-обертка, который хранит std::vector
    // Он должен быть простым и не содержать логики команд
    template<typename TBufferElementData>
    struct DynamicBuffer final : iBaseDynamicBuffer {
//        static_assert(std::is_base_of_v<iBufferElementData, TBufferElementData>,
//                      "DynamicBuffer<TBufferElementData>: TBufferElementData must inherit iBufferElementData");
//        static_assert(!std::is_empty_v<TBufferElementData>,
//                      "DynamicBuffer<TBufferElementData>: TBufferElementData must not be empty");

    public:
        // ✅ Данные буфера хранятся здесь
        std::vector<TBufferElementData> data_;

        // ----------------------------------------------------------------------
        // 3. API для работы с буфером
        // ----------------------------------------------------------------------
        // Мы предоставляем прямой доступ к вектору через эти методы.
        // Логика добавления, удаления и т.д. будет внутри DynamicBufferSystem.
        using value_type      = TBufferElementData;
        using iterator        = typename std::vector<TBufferElementData>::iterator;
        using const_iterator  = typename std::vector<TBufferElementData>::const_iterator;

        iterator        begin()       noexcept { return data_.begin(); }
        const_iterator  begin() const noexcept { return data_.begin(); }
        iterator        end()         noexcept { return data_.end(); }
        const_iterator  end()   const noexcept { return data_.end(); }

        bool   empty() const noexcept { return data_.empty(); }
        size_t size()  const noexcept { return data_.size(); }

        // Модификация
        void clear() noexcept { data_.clear(); }
        void reserve(size_t n) { data_.reserve(n); }

        void push_back(const TBufferElementData& e)       { data_.push_back(e); }
        void push_back(TBufferElementData&& e)            { data_.push_back(std::move(e)); }
        template<typename... Args>
        TBufferElementData&   emplace_back(Args&&... args){ return data_.emplace_back(std::forward<Args>(args)...); }

        // Доступ
        TBufferElementData&       operator[](size_t i)       { return data_[i]; }
        const TBufferElementData& operator[](size_t i) const { return data_[i]; }

        // Оставляем конструкторы и операторы, как в вашем коде
        DynamicBuffer() = default;
        DynamicBuffer(const DynamicBuffer&) = delete;
        DynamicBuffer& operator=(const DynamicBuffer&) = delete;
        DynamicBuffer(DynamicBuffer&&) = default;
        DynamicBuffer& operator=(DynamicBuffer&&) = default;
    };
}