import { defineNuxtConfig } from 'nuxt/config';

// --- 1. Определение Констант Плагина ---
const PLUGIN_ID = 'Viewport';
const PLUGIN_TAG_NAME = `plugin-${PLUGIN_ID}`;
const ENTRY_SCRIPT_NAME = 'plugin-webcomponent.js'; // Имя выходного JS-файла

// --- Конец определения констант ---

const IS_DEV = process.env.NODE_ENV === 'development';

export default defineNuxtConfig({
    compatibilityDate: '2025-07-15',
    devtools: { enabled: true },

    // --- Общие Настройки Nuxt ---
    ssr: false,
    router: {
        options: {
            hashMode: true,
        }
    },

    nitro: {
        // Указываем Nitro, куда выводить публичные ассеты
        output: {
            publicDir: 'dist'
        },
        prerender: {
            crawlLinks: false,
            routes: ['/'],
        }
    },
    app: IS_DEV ? undefined : {
        // Убираем префикс _nuxt/ из путей ассетов ТОЛЬКО для PROD сборки
        baseURL: '/',
        buildAssetsDir: '',
    },

    // --- Плагины ---
    plugins: [
        // '~/plugins/plugin-entry.client.ts',
    ],

    modules: ['@nuxt/ui-pro'],

    devServer: {
        port: 33001,
        host: '0.0.0.0'
    },

    // --- Настройка Vite/Rollup (КЛЮЧЕВОЙ МОМЕНТ) ---
    vite: {
        define: {
            'import.meta.env.VITE_PLUGIN_TAG_NAME': JSON.stringify(PLUGIN_TAG_NAME)
        },

        server: {
            cors: true,
            hmr: {
                protocol: 'ws',
                host: 'localhost',
                port: 33001
            }
        },

        build: {
            cssCodeSplit: false,
            outDir: 'dist',
            target: 'esnext',
            minify: true,

            rollupOptions: {
                // !!! КРИТИЧЕСКОЕ ИЗМЕНЕНИЕ: Vue теперь внешний (external) !!!
                // Это заставит Web Component использовать Vue из Host-приложения.
                external: ['vue'],

                output: {
                    entryFileNames: ENTRY_SCRIPT_NAME,
                    chunkFileNames: ENTRY_SCRIPT_NAME,
                    assetFileNames: ({ name }) => {
                        if (name && name.endsWith('.css')) return 'style.css';
                        return ENTRY_SCRIPT_NAME;
                    },
                    format: 'esm',

                    manualChunks: undefined,
                    inlineDynamicImports: true,
                },
            }
        },
    },

    // --- Дополнительные настройки ---
    components: false, // Отключаем автоимпорт
    imports: {
        autoImport: false, // Отключаем автоимпорт
    },
    css: [
        // Добавьте сюда ваши глобальные CSS, если они есть
    ],
    //... другие настройки
});
