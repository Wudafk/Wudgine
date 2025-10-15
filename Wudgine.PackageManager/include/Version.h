#pragma once


// <<< НОВЫЙ КОД: Начало блока для работы с версиями (SemVer) >>>

// Класс для представления и сравнения семантических версий (Major.Minor.Patch)
struct Version {
    int major = 0, minor = 0, patch = 0, variant = 0;

    Version() = default;

    Version(const std::string& versionStr) {
        // Простой парсер для "X.Y.Z"
        std::sscanf(versionStr.c_str(), "%d.%d.%d.%d", &major, &minor, &patch, &variant);
    }

    // Оператор сравнения (C++20 spaceship operator).
    // Он автоматически генерирует ==, !=, <, >, <=, >=
    auto operator<=>(const Version& other) const = default;

    // Для отладки
    std::string toString() const {
        return std::to_string(major) + "." + std::to_string(minor) + "." + std::to_string(patch) + "." + std::to_string(variant);
    }
};

// Класс для представления требований к версии (например, "^1.2.3" или "auto")
class VersionRequirement {
public:
    enum class Type {
        AUTO,      // auto или * или latest
        EXACT,     // 1.2.3
        CARET,     // ^1.2.3
        TILDE,     // ~1.2.3
        GT,        // >1.2.3
        GTE,       // >=1.2.3
        LT,        // <1.2.3
        LTE,       // <=1.2.3
    };

private:
    Type type_ = Type::EXACT;
    Version baseVersion_;

public:
    VersionRequirement(const std::string& reqStr) {
        if (reqStr == "auto" || reqStr == "*" || reqStr == "latest") {
            type_ = Type::AUTO;
            return;
        }

        std::string versionPart = reqStr;

        if (reqStr.starts_with('^')) {
            type_ = Type::CARET;
            versionPart = reqStr.substr(1);
        } else if (reqStr.starts_with('~')) {
            type_ = Type::TILDE;
            versionPart = reqStr.substr(1);
        } else if (reqStr.starts_with(">=")) {
            type_ = Type::GTE;
            versionPart = reqStr.substr(2);
        } else if (reqStr.starts_with("<=")) {
            type_ = Type::LTE;
            versionPart = reqStr.substr(2);
        } else if (reqStr.starts_with('>')) {
            type_ = Type::GT;
            versionPart = reqStr.substr(1);
        } else if (reqStr.starts_with('<')) {
            type_ = Type::LT;
            versionPart = reqStr.substr(1);
        } else {
            type_ = Type::EXACT;
        }
        baseVersion_ = Version(versionPart);
    }

    bool isSatisfiedBy(const Version& version) const {
        switch (type_) {
            case Type::AUTO:
                return true; // Любая версия подходит
            case Type::EXACT:
                return version == baseVersion_;
            case Type::GT:
                return version > baseVersion_;
            case Type::GTE:
                return version >= baseVersion_;
            case Type::LT:
                return version < baseVersion_;
            case Type::LTE:
                return version <= baseVersion_;
            case Type::TILDE: // ~1.2.3 -> >=1.2.3 и <1.3.0
                return version >= baseVersion_ &&
                       version.major == baseVersion_.major &&
                       version.minor == baseVersion_.minor;
            case Type::CARET: { // ^1.2.3 -> >=1.2.3 и <2.0.0
                if (baseVersion_.major > 0) {
                    return version >= baseVersion_ && version.major == baseVersion_.major;
                }
                // ^0.2.3 -> >=0.2.3 и <0.3.0
                if (baseVersion_.minor > 0) {
                    return version >= baseVersion_ &&
                           version.major == 0 &&
                           version.minor == baseVersion_.minor;
                }
                // ^0.0.3 -> только 0.0.3
                return version == baseVersion_;
            }
        }
        return false;
    }
};

// <<< НОВЫЙ КОД: Конец блока для работы с версиями >>>