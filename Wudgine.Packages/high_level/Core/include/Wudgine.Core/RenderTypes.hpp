#pragma once

namespace Wudgine::Core {
    // API-независимое перечисление для операций сравнения глубины.
    enum class DepthCompareOp {
        Never,
        Less,
        Equal,
        Always,
        LessOrEqual,
        Greater,
        NotEqual,
        GreaterOrEqual,
        // Добавьте другие необходимые операции
    };
}
