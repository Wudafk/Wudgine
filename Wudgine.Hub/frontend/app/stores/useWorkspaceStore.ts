import { defineStore } from 'pinia';

// Интерфейс для панели/окна
interface Workspace {
    id: string; // Уникальный ID плагина/панели (например, 'plugin-a')
    scriptUrl: string; // URL JS-бандла плагина (file:// или http://)
    // Дополнительные свойства для макета Blender
    width: number;
    height: number;

    windows: Window;
}

// Интерфейс для всего макета
interface WorkspaceConfig {
    workspaces: Workspace[];
    // Можно добавить более сложную структуру: дерево разделений, активные вкладки и т.д.
}

export const useWorkspaceStore = defineStore('workspaceStore', {
    state: (): WorkspaceConfig => ({
        workspaces: [], // Изначально нет открытых плагинов
    }),

    actions: {
        /**
         * Добавляет новую панель плагина в макет.
         * Эту функцию вызывает ваш C++ API через мост window.AppHost.
         */
        addWorkspace(newWorkspace: { id: string, options: any }) {
            if (this.workspaces.some(p => p.id === newWorkspace.id)) {
                console.warn(`Workspace with ID ${newWorkspace.id} is already added.`);
                return;
            }

            this.workspaces.push({
                ...newWorkspace,
                windows: [],
            });
            console.log(`Workspace added: ${newWorkspace.id}`);
            console.log(`this.workspaces: `, this.workspaces[0].windows);
        },

        addWindow(workspaceId: string, newWindow: { id: string }) {
            const workspace = this.workspaces.find(p => p.id === workspaceId);
            if (!workspace) {
                console.warn(`No have Workspace with ID ${workspaceId}.`);
                return;
            }
            console.log(`workspace s: `, workspace);

            if (workspace.windows.some(p => p.id === newWindow.id)) {
                console.warn(`Window with ID ${newWindow.id} is already open.`);
                return;
            }

            workspace.windows.push({
                ...newWindow,
            });
            console.log(`Window added: ${newWindow.id}`);
        },

        /**
         * Закрывает панель (например, по запросу плагина через Custom Event).
         */
        removePanel(id: string) {
            this.workspaces = this.workspaces.filter(p => p.id !== id);
            console.log(`Workspace removed: ${id}`);
        },
    },
    getters: {
        // Можно добавить геттер для получения списка активных плагинов
    }
});