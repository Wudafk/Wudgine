#pragma once
namespace ECS {

    enum ComponentFieldTraits : uint16_t {
        READ_ONLY    = 1 << 0,
        SERIALIZABLE = 1 << 1,
        HIDDEN       = 1 << 2
    };

}