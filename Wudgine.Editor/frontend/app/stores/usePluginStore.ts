import { defineStore } from 'pinia';

// Интерфейс для панели/окна
interface Panel {
    id: string; // Уникальный ID плагина/панели (например, 'plugin-a')
    scriptUrl: string; // URL JS-бандла плагина (file:// или http://)
    // Дополнительные свойства для макета Blender
    width: number;
    height: number;
}

// Интерфейс для всего макета
interface LayoutConfig {
    panels: Panel[];
    // Можно добавить более сложную структуру: дерево разделений, активные вкладки и т.д.
}

export const usePluginStore = defineStore('pluginStore', {
    state: (): LayoutConfig => ({
        panels: [], // Изначально нет открытых плагинов
    }),

    actions: {
        /**
         * Добавляет новую панель плагина в макет.
         * Эту функцию вызывает ваш C++ API через мост window.AppHost.
         */
        addPanel(newPanel: { id: string, scriptUrl: string, rect: any }) {
            // if (this.panels.some(p => p.id === newPanel.id)) {
            //     console.warn(`Panel with ID ${newPanel.id} is already open.`);
            //     return;
            // }

            this.panels.push({
                ...newPanel,
            });
            console.log(`Plugin panel added: ${newPanel.id}`);
        },

        /**
         * Закрывает панель (например, по запросу плагина через Custom Event).
         */
        removePanel(id: string) {
            this.panels = this.panels.filter(p => p.id !== id);
            console.log(`Plugin panel removed: ${id}`);
        },

        /**
         * Обновляет размеры панели (для логики изменения размера в BlenderLayout).
         */
        updatePanelSize(id: string, width: number, height: number) {
            const panel = this.panels.find(p => p.id === id);
            if (panel) {
                panel.width = width;
                panel.height = height;
            }
        }
    },
    getters: {
        // Можно добавить геттер для получения списка активных плагинов
    }
});