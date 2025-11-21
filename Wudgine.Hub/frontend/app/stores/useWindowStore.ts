import { defineStore } from 'pinia';

// Интерфейс для панели/окна
interface Window {
    id: string; // Уникальный ID плагина/панели (например, 'plugin-a')
}

// Интерфейс для всего макета
interface WorkspaceConfig {
    windows: Window[];
    // Можно добавить более сложную структуру: дерево разделений, активные вкладки и т.д.
}

export const useWindowStore = defineStore('windowStore', {
    state: (): WorkspaceConfig => ({
        windows: [], // Изначально нет открытых плагинов
    }),

    actions: {
        /**
         * Добавляет новую панель плагина в макет.
         * Эту функцию вызывает ваш C++ API через мост window.AppHost.
         */
        addWindow(newWindow: { id: string }) {
            if (this.windows.some(p => p.id === newWindow.id)) {
                console.warn(`Window with ID ${newWindow.id} is already open.`);
                return;
            }

            this.windows.push({
                ...newWindow,
            });
            console.log(`Window added: ${newWindow.id}`);
        },

        /**
         * Закрывает панель (например, по запросу плагина через Custom Event).
         */
        removeWindow(id: string) {
            this.windows = this.windows.filter(p => p.id !== id);
            console.log(`Window removed: ${id}`);
        },
    },
    getters: {
        // Можно добавить геттер для получения списка активных плагинов
    }
});