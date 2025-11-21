// plugins/appHostApi.client.ts (В вашем главном Nuxt-приложении)

import { usePluginStore } from '~/stores/usePluginStore'; // Импорт созданного Pinia Store

export default defineNuxtPlugin(() => {
    const pluginStore = usePluginStore();
    const windowStore = useWindowStore();

    // Создаем глобальный объект, доступный из C++ (через EvaluateScript)
    const editorHost = {
        /**
         * Вызывается C++ кодом (через Ultralight's EvaluateScript)
         * для открытия нового окна плагина.
         * * @param id ID плагина/панели
         * @param scriptUrl URL скрипта (http:// для dev, file:// для prod)
         */
        OpenPlugin: (id: string, scriptUrl: string, rect: any) => {
            console.log(`from browser OpenPlugin = ${id}; url = ${scriptUrl}`);

            pluginStore.addPanel({ id, scriptUrl, rect});
        },
        OpenWindow: (id: string) => {
            console.log(`from browser OpenPlugin = ${id}`);

            windowStore.addWindow({ id });
        },

        // Можно добавить другие методы, например, window.EditorHost.closeAll()
    };

    // Делаем объект доступным глобально
    window.EditorHost = editorHost;

    // Дополнительно: Регистрируем Custom Event listener для закрытия
    window.addEventListener('plugin-close', (event: CustomEvent) => {
        if (event.detail && event.detail.pluginId) {
            pluginStore.removePanel(event.detail.pluginId);
        }
    });
});