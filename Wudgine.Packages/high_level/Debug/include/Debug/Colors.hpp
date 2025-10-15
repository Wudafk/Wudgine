#pragma once

#include <string>

namespace Debug {
    namespace Colors {
        // =============
        // === COLOR ===
        // =============
        const std::string TEXT_COLOR_CALLSTACK_SAVED = "\033[38;2;212;175;55m";
        const std::string TEXT_COLOR_CALLSTACK_SAVED_GD = "#D4AF37";

        // < PINK_SOFT
        const std::string TEXT_COLOR_PINK_SOFT_TERM = "\033[38;2;255;182;193m";
        const std::string TEXT_COLOR_PINK_SOFT_GODOT = "#FFB6C1";

        // #if defined(GODOT_BUILD) && GODOT_BUILD
#if GODOT_BUILD == 1
        const std::string TEXT_COLOR_SOFT_PINK = TEXT_COLOR_PINK_SOFT_GODOT;
#else
        const std::string TEXT_COLOR_PINK_SOFT = TEXT_COLOR_PINK_SOFT_TERM;
#endif
        // PINK_SOFT >

        // < PURPLE_SOFT
        const std::string TEXT_COLOR_PURPLE_SOFT_TERM = "\033[38;2;180;150;255m";
        const std::string TEXT_COLOR_PURPLE_SOFT_GODOT = "#B496FF";
#if GODOT_BUILD == 1
        const std::string TEXT_COLOR_PURPLE_SOFT = TEXT_COLOR_PURPLE_SOFT_GODOT;
#else
        const std::string TEXT_COLOR_PURPLE_SOFT = TEXT_COLOR_PURPLE_SOFT_TERM;
#endif
        // PURPLE_SOFT >

        // < GRAY_DARK
        const std::string TEXT_COLOR_GRAY_DARK_TERM = "\033[38;2;128;128;128m";
        const std::string TEXT_COLOR_GRAY_DARK_GODOT = "#808080";
#if GODOT_BUILD == 1
        const std::string TEXT_COLOR_GRAY_DARK = TEXT_COLOR_GRAY_DARK_GODOT;
#else
        const std::string TEXT_COLOR_GRAY_DARK = TEXT_COLOR_GRAY_DARK_TERM;
#endif
        // GRAY_DARK >


        // < GRAY_LIGHT
        const std::string TEXT_COLOR_GRAY_LIGHT_TERM = "\033[38;2;192;192;192m";
        const std::string TEXT_COLOR_GRAY_LIGHT_GODOT = "#C0C0C0";
#if GODOT_BUILD == 1
        const std::string TEXT_COLOR_GRAY_LIGHT = TEXT_COLOR_GRAY_LIGHT_GODOT;
#else
        const std::string TEXT_COLOR_GRAY_LIGHT = TEXT_COLOR_GRAY_LIGHT_TERM;
#endif
        // GRAY_LIGHT >

        // < GREEN_EMERALD
        const std::string TEXT_COLOR_GREEN_EMERALD_TERM = "\033[38;2;102;153;102m";
        const std::string TEXT_COLOR_GREEN_EMERALD_GODOT = "#669966";
#if GODOT_BUILD == 1
        const std::string TEXT_COLOR_GREEN_EMERALD = TEXT_COLOR_GREEN_EMERALD_GODOT;
#else
        const std::string TEXT_COLOR_GREEN_EMERALD = TEXT_COLOR_GREEN_EMERALD_TERM;
#endif
        // GREEN_EMERALD >

        // < GREEN_FOREST
        const std::string TEXT_COLOR_GREEN_FOREST_TERM = "\033[38;2;80;140;80m";
        const std::string TEXT_COLOR_GREEN_FOREST_GODOT = "#508C50";
#if GODOT_BUILD == 1
        const std::string TEXT_COLOR_GREEN_FOREST = TEXT_COLOR_GREEN_FOREST_GODOT;
#else
        const std::string TEXT_COLOR_GREEN_FOREST = TEXT_COLOR_GREEN_FOREST_TERM;
#endif
        // GREEN_FOREST >

        // < GREEN_BRIGHT
        const std::string TEXT_COLOR_GREEN_BRIGHT_TERM = "\033[38;2;152;251;152m";
        const std::string TEXT_COLOR_GREEN_BRIGHT_GODOT = "#98FB98";
#if GODOT_BUILD == 1
        const std::string TEXT_COLOR_GREEN_BRIGHT = TEXT_COLOR_GREEN_BRIGHT_GODOT;
#else
        const std::string TEXT_COLOR_GREEN_BRIGHT = TEXT_COLOR_GREEN_BRIGHT_TERM;
#endif
        // GREEN_BRIGHT >

        // < CYAN_SOFT
        const std::string TEXT_COLOR_CYAN_SOFT_TERM = "\033[38;2;85;210;225m";
        const std::string TEXT_COLOR_CYAN_SOFT_GODOT = "#55d2e1";
#if GODOT_BUILD == 1
            const std::string TEXT_COLOR_CYAN_SOFT = TEXT_COLOR_CYAN_SOFT_GODOT;
#else
        const std::string TEXT_COLOR_CYAN_SOFT = TEXT_COLOR_CYAN_SOFT_TERM;
#endif
        // CYAN_SOFT >
        // =============
        // === TYPES ===
        // =============


        // < WHITE_STRONG
        const std::string TEXT_COLOR_WHITE_TERM = "\033[38;2;255;255;255m"; // чисто белый для терминала
        const std::string TEXT_COLOR_WHITE_GODOT = "#ffffff"; // чисто белый для Godot
#if GODOT_BUILD == 1
            const std::string TEXT_COLOR_WHITE = TEXT_COLOR_WHITE_GODOT;
#else
        const std::string TEXT_COLOR_WHITE = TEXT_COLOR_WHITE_TERM;
#endif
        // WHITE_STRONG >


        // < LOG
        const std::string TEXT_COLOR_LOG_TERM = "\033[38;2;147;179;242m";
        const std::string TEXT_COLOR_LOG_GODOT = "#93b3f2";
#if GODOT_BUILD == 1
            const std::string TEXT_COLOR_LOG = TEXT_COLOR_LOG_GODOT;
#else
        const std::string TEXT_COLOR_LOG = TEXT_COLOR_LOG_TERM;
#endif
        // LOG >

        // < WARNING
        const std::string TEXT_COLOR_WARNING_TERM = "\033[38;2;255;165;0m";
        const std::string TEXT_COLOR_WARNING_GODOT = "#FFA500";
#if GODOT_BUILD == 1
        const std::string TEXT_COLOR_WARNING = TEXT_COLOR_WARNING_GODOT;
#else
        const std::string TEXT_COLOR_WARNING = TEXT_COLOR_WARNING_TERM;
#endif
        // WARNING >

        // < ERROR
        const std::string TEXT_COLOR_ERROR_TERM = "\033[38;2;238;128;113m";
        const std::string TEXT_COLOR_ERROR_GODOT = "#ee8071";
#if GODOT_BUILD == 1
        const std::string TEXT_COLOR_ERROR = TEXT_COLOR_ERROR_GODOT;
#else
        const std::string TEXT_COLOR_ERROR = TEXT_COLOR_ERROR_TERM;
#endif
        // ERROR >

        // < FATAL_ERROR
        const std::string TEXT_COLOR_FATAL_ERROR_TERM = "\033[38;2;238;128;113m";
        const std::string TEXT_COLOR_FATAL_ERROR_GODOT = "#ee8071";
#if GODOT_BUILD == 1
        const std::string TEXT_COLOR_FATAL_ERROR = TEXT_COLOR_FATAL_ERROR_GODOT;
#else
        const std::string TEXT_COLOR_FATAL_ERROR = TEXT_COLOR_FATAL_ERROR_TERM;
#endif
        // FATAL_ERROR >

        // < THROW
        const std::string TEXT_COLOR_THROW_TERM = "\033[38;2;200;70;60m";
        const std::string TEXT_COLOR_THROW_GODOT = "#C8463C";
#if GODOT_BUILD == 1
        const std::string TEXT_COLOR_THROW = TEXT_COLOR_THROW_GODOT;
#else
        const std::string TEXT_COLOR_THROW = TEXT_COLOR_THROW_TERM;
#endif
        // THROW >

        // < ASSERT
        // Use a bright orange to signify a developer-only check
        const std::string TEXT_COLOR_ASSERT_TERM = "\033[38;2;255;165;0m"; // Ярко-оранжевый
        const std::string TEXT_COLOR_ASSERT_GODOT = "#FFA500";
#if GODOT_BUILD == 1
        const std::string TEXT_COLOR_ASSERT = TEXT_COLOR_ASSERT_GODOT;
#else
        const std::string TEXT_COLOR_ASSERT = TEXT_COLOR_ASSERT_TERM;
#endif
        // ASSERT >


        // =============
        // === STYLE ===
        // =============
        const std::string RESET = "\033[0m";
        const std::string BOLD = "\033[1m";
        const std::string UNDERLINE = "\033[4m";
        const std::string ITALIC = "\033[3m";
        const std::string REVERSE_COLOR_BACKGROUND = "\033[7m";

        const std::string BOLD_GODOT_BEGIN = "[b]";
        const std::string BOLD_GODOT_END = "[/b]";

        const std::string ITALIC_GODOT_BEGIN = "[i]";
        const std::string ITALIC_GODOT_END = "[/i]";

        const std::string UNDERLINE_GODOT_BEGIN = "[u]";
        const std::string UNDERLINE_GODOT_END = "[/u]";

        static std::string GodotColorBegin(std::string p_color) {
#if GODOT_BUILD == 1
                    return "[color=" + p_color + "]";
#else
            return p_color;
#endif
        }

        static std::string GodotColorEnd() {
#if GODOT_BUILD == 1
                    return "[/color]";
#else
            return Colors::RESET;
#endif
        }

        // =============
        // === DEBUG ===
        // =============
        const std::string MESSAGE_COLOR_LOG = TEXT_COLOR_WHITE_TERM;

        const std::string MESSAGE_COLOR_WARNING = TEXT_COLOR_WARNING;
        
        const std::string MESSAGE_COLOR_ERROR = TEXT_COLOR_ERROR;

        const std::string MESSAGE_COLOR_FATAL_ERROR = TEXT_COLOR_FATAL_ERROR;

        const std::string MESSAGE_COLOR_THROW = TEXT_COLOR_THROW;

        const std::string MESSAGE_COLOR_ASSERT = TEXT_COLOR_ASSERT;

        const std::string MESSAGE_COLOR_CALLSTACK = TEXT_COLOR_GRAY_LIGHT;
    }
}
