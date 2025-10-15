#pragma once

#include <unordered_map>
#include <functional> // для std::hash

namespace Debug {

    static const std::unordered_map<MessageStreamType, std::string> messageStreamIcons = {
        {MessageStreamType::Info, "💬"},
        {MessageStreamType::Log, "📝"},
        {MessageStreamType::Warning, "⚠️"},
        {MessageStreamType::Error, "❌"},
        {MessageStreamType::FatalError, "☠️"},
        {MessageStreamType::Throw, "🪃"},
        {MessageStreamType::Assert, "🧪"},
        // { MessageStreamType::Debug,   "🐞" },
        // { MessageStreamType::Success, "✅" }
    };

    static const std::unordered_map<std::string, MessageStreamType> debugStreamIconsReverse = [] {
        std::unordered_map<std::string, MessageStreamType> reverse;
        for (const auto& [type, icon] : messageStreamIcons) {
            reverse[icon] = type;
        }
        return reverse;
    }();

    static std::string convertMessageStreamTypeToTextIcon(MessageStreamType p_messageStreamType) {
        auto it = messageStreamIcons.find(p_messageStreamType);
        if (it != messageStreamIcons.end()) {
            return it->second;
        }
        return "❓"; // fallback для неизвестных типов
    }

    static MessageStreamType convertTextIconToDebugStreamType(const std::string& p_textIcon) {
        auto it = debugStreamIconsReverse.find(p_textIcon);
        if (it != debugStreamIconsReverse.end()) {
            return it->second;
        }
        return MessageStreamType::Info; // fallback
    }

    static const std::unordered_map<MessageStreamType, std::string>& getDebugStreamIconsMap() {
        return messageStreamIcons;
    }
}
