#pragma once

// Где-нибудь в глобальных типах
using RenderLayerMask = uint32_t;

enum RenderLayer : RenderLayerMask {
    NONE    = 0,
    SCENE_RED  = (1 << 0), // 1
    SCENE_BLUE = (1 << 1), // 2
    UI         = (1 << 2), // 4
    ALL        = 0xFFFFFFFF
};