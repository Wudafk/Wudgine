// wgecs/network/src/multiplayer/components/NetworkReplicatedComponent.hpp
#pragma once

namespace Network { // Или namespace MyGame, если хотите строгую изоляцию
    // Если NetworkReplicatedComponent будет использоваться в коде MyGame,
    // но при этом определен в Core, это может быть не идеально.
    // Рекомендуется: namespace MyGame::NetworkComponents { ... }
    // Но для сохранения совместимости с предыдущим кодом оставим Core.

    // Компонент-метка для сущностей, подлежащих сетевой репликации.
    // Это чисто сетевой концепт.
    struct NetworkReplicatedComponent { // <--- ИЗМЕНЕНО: теперь с суффиксом Component
        // Возможно, здесь будут поля для флагов репликации, владельца и т.д.
        int replication_group_id = 0;
    };

} // namespace Core (или MyGame)