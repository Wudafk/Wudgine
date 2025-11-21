// vite.config.ts (Финальная версия с алиасами)
import { defineConfig } from 'vite'
import vue from '@vitejs/plugin-vue'
import { resolve, dirname } from 'path'
import { fileURLToPath } from 'url'

// Получаем __dirname в ESM-контексте
const __dirname = dirname(fileURLToPath(import.meta.url));
const entryPath = resolve(__dirname, 'app/plugins/web-component.client.ts');

// 💡💡💡 ДОБАВЬТЕ ЭТУ СТРОКУ 💡💡💡
console.log('Attempting to resolve entry file at:', entryPath);
// --- Константы ---
const PLUGIN_ID = 'Viewport'
const ENTRY_SCRIPT_NAME = `plugin-${PLUGIN_ID.toLowerCase()}.js`

export default defineConfig({
    plugins: [
        vue({
            customElement: true
        })
    ],

    // 💡💡💡 КЛЮЧЕВОЕ ИЗМЕНЕНИЕ: Добавляем разрешение алиасов 💡💡💡
    resolve: {
        alias: {
            // Говорим Vite, что `~/` и `@/` ссылаются на корневую папку проекта
            '~': resolve(__dirname, 'app'),
            '@': resolve(__dirname, 'app'),
        }
    },

    build: {
        // cssCodeSplit: true,
        lib: {
            entry: entryPath,
            name: PLUGIN_ID,
            fileName: () => ENTRY_SCRIPT_NAME,
            formats: ['es'],
        },
        rollupOptions: {
            // Не встраиваем эти библиотеки в бандл
            external: ['vue',
                // 'pinia',
                // 'vue-router'
            ],
        },
        outDir: 'dist',
    },
})