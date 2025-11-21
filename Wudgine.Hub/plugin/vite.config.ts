// [plugin-project]/vite.config.ts
import { defineConfig } from 'vite'
import vue from '@vitejs/plugin-vue'
import { resolve, dirname } from 'path'
import { fileURLToPath } from 'url'
// import css from 'rollup-plugin-css-only';
const __dirname = dirname(fileURLToPath(import.meta.url));
import cssInjectedByJs from 'vite-plugin-css-injected-by-js'; // Если плагин доступен
export default defineConfig({
    plugins: [
        vue(),
        cssInjectedByJs()
        // !!! КЛЮЧЕВОЕ ДОБАВЛЕНИЕ !!!
        // Настраиваем плагин так, чтобы он не создавал внешний CSS-файл
        // css({
        //     output: false, // <-- Отключаем вывод отдельного CSS-файла
        //     // output: 'plugin_viewport_injected.css', // или можно указать имя файла,
        //     // если вы хотите его анализировать,
        //     // но не загружать
        //     inject: true // В некоторых случаях требуется, чтобы плагин знал о необходимости инъекции
        // }),
    ],
    resolve: {
        alias: {
            '~': resolve(__dirname, 'app'),
            '@': resolve(__dirname, 'app'),
        }
    },
    build: {
        cssCodeSplit: false,
        lib: {
            entry: resolve(__dirname, 'app/entry.ts'),
            formats: ['es'],
            fileName: 'plugin-viewport',
        },
        rollupOptions: {
            // 💡 5. Vue должен быть внешним, чтобы плагин использовал Vue из Хоста
            external: ['vue', '@vue/runtime-core', '@nuxt/ui', '#components'],
            output: {
                globals: {
                    vue: 'Vue', // Говорим, что 'vue' - это window.Vue

                },
                // assetFileNames: (assetInfo) => {
                //     if (assetInfo.name.endsWith('.css')) {
                //         // 💡 ФИНАЛЬНЫЙ ХАК: Даем ему имя JS-ассета
                //         return 'assets/styles.js';
                //     }
                //     return assetInfo.name;
                // }
                // assetFileNames: (assetInfo) => {
                //     // Запрещаем Rollup генерировать файл .css
                //     if (assetInfo.name.endsWith('.css')) {
                //         return 'assets/temp_ignore.js'; // или возвращаем другое расширение
                //     }
                //     return assetInfo.name;
                // }
            },

        },
        outDir: 'dist',
    },
})