// nuxt.config.ts (Упрощенная версия ТОЛЬКО для `pnpm run dev`)
import { defineNuxtConfig } from 'nuxt/config';

export default defineNuxtConfig({
    // Стандартные настройки для разработки клиентского приложения
    ssr: false,
    devtools: { enabled: true },
    css: ['~/assets/css/main.css'],

    // 💡 КЛЮЧЕВОЙ МОМЕНТ:
    // Мы больше не указываем здесь никаких плагинов вручную.
    // Nuxt автоматически найдет и подключит `mock-api.client.ts`,
    // потому что он лежит в папке `plugins/`.
    // Файл `web-component.client.ts` будет просто проигнорирован,
    // так как он используется только для сборки через `vite.config.ts`.

    modules: [
        // "nuxt-single-html",
        '@nuxt/ui-pro'
    ],

    vite: {
        server: {
            headers: {
                // Разрешаем любой домен (*) получать ресурсы
                'Access-Control-Allow-Origin': '*',
                'Access-Control-Allow-Methods': 'GET,HEAD,PUT,PATCH,POST,DELETE',
                'Access-Control-Allow-Headers': 'Content-Type, X-Requested-With, Authorization',
            },
            cors: true, // Для того чтобы хост мог загрузить Dev-модули по HTTP, Dev-сервер плагина должен разрешить запросы с других источников (CORS).
            // Это помогает при необходимости HMR, если Ultralight его поддерживает
            // hmr: {
            //     protocol: 'ws',
            //     host: 'localhost',
            //     port: 33002
            // }
        },
    },

    // Явно включаем авто-импорты, чтобы `defineNuxtPlugin` был доступен.
    imports: {
        autoImport: true,
    }
});