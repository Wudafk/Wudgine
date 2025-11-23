// plugins/00.vue-runtime-export.client.ts (Добавить в Nuxt Host App)

import { defineNuxtPlugin } from '#app';
// Импортируем все необходимые функции из локального (хостового) пакета vue
import {
    defineCustomElement,
    defineComponent,
    h,
    createApp,
    effectScope,
    ref,
    onMounted
} from 'vue';

// Определяем глобальный объект для экспорта
declare global {
    interface Window {
        VueHost?: {
            defineCustomElement: typeof defineCustomElement;
            defineComponent: typeof defineComponent;
            h: typeof h;
            createApp: typeof createApp;
            effectScope: typeof effectScope;
            ref: typeof ref;
            onMounted: typeof onMounted;
        };
    }
}

export default defineNuxtPlugin(() => {
    if (typeof window !== 'undefined') {
        // Экспортируем ключевые функции Vue, которые нужны Web Component
        window.VueHost = {
            defineCustomElement,
            defineComponent,
            h,
            createApp,
            effectScope,
            ref,
            onMounted,
        };
        console.log("[Host App] Exported essential Vue runtime functions to window.VueHost.");
    }
});


// // plugins/01.host-context-provider.client.ts
//
// import { defineNuxtPlugin } from '#app';
// import { useRouter } from '#imports';
//
// // Определяем интерфейс для сервисов, предоставляемых Хостом
// interface HostServices {
//     router: any;
//     fetch: typeof globalThis.fetch;
// }
//
// export default defineNuxtPlugin((nuxtApp) => {
//     // Получаем необходимые сервисы хоста
//     const router = useRouter();
//
//     // Создаем объект сервисов
//     const hostServices: HostServices = {
//         router: router,
//         fetch: globalThis.fetch.bind(globalThis), // Используем нативный fetch
//         // Добавьте другие сервисы, которые вы хотите шарить (например, $i18n, $pinia)
//     };
//
//     // Прикрепляем его к глобальному объекту Window
//     // Это единственный способ, который гарантированно работает через границы модулей.
//     if (process.env.NODE_ENV === 'production' && typeof window !== 'undefined') {
//         (window as any).__NUXT_HOST_SERVICES__ = hostServices;
//         console.log("[Host App] Provided Nuxt services to window for plugin access.");
//     }
// });
