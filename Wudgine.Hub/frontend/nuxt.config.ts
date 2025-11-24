// import { viteSingleFile } from "vite-plugin-singlefile";

import tailwindcss from "@tailwindcss/vite";
//@ts-ignore
import {fileURLToPath} from "node:url";

// https://nuxt.com/docs/api/configuration/nuxt-config
export default defineNuxtConfig({
    compatibilityDate: '2025-07-15',
    devtools: {enabled: true},

    // Отключите SSR, так как для одного файла он не нужен.
    ssr: false,
    // router: {
    //     options: {
    //         hashMode: true,
    //     }
    // },

    // vite: {
    //   plugins: [
    //     viteSingleFile(),
    //   ],
    //   build: {
    //     rollupOptions: {
    //       output: {
    //         entryFileNames: "assets/[name].js",
    //         chunkFileNames: "assets/[name].js",
    //         assetFileNames: "assets/[name].[ext]"
    //       }
    //     }
    //   }
    // },
    plugins: [
        // '~/Wudgine/WudgineRuntime.client.ts',
    ],

    proxy: {
        // Simple proxy
        '/api': 'https://github.com',
    },

    router: {
        options: {
            hashMode: true
        }
    },
    routeRules: {
        '/**': {
            cors: true,
            headers: {
                'Access-Control-Allow-Origin': '*', // Для разработки можно '*', для прода - конкретный домен
                'Access-Control-Allow-Methods': 'GET',
            }
        }
    },
    vite: {
        plugins: [
            tailwindcss(),
        ],
        server: {
            // !!! АГРЕССИВНЫЙ МЕТОД: Явно устанавливаем заголовки !!!
            // Это обходит возможные ограничения Vite/Nuxt, устанавливая заголовок
            // для всех ответов Dev-сервера.
            // headers: {
            //     // Разрешаем любой домен (*) получать ресурсы
            //     'Access-Control-Allow-Origin': '*',
            //     'Access-Control-Allow-Methods': 'GET,HEAD,PUT,PATCH,POST,DELETE',
            //     'Access-Control-Allow-Headers': 'Content-Type, X-Requested-With, Authorization',
            // },
            cors: true, // Для того чтобы хост мог загрузить Dev-модули по HTTP, Dev-сервер плагина должен разрешить запросы с других источников (CORS).
            // Это помогает при необходимости HMR, если Ultralight его поддерживает
            hmr: {
                protocol: 'ws',
                host: 'localhost',
                port: 33001
            }
        },
        // plugins: [
        //     tailwindcss(),
        //     {
        //         name: 'no-hmr-client',
        //         apply: 'serve',
        //         transform(code, id) {
        //             // Ищем код, который инициирует клиент HMR
        //             if (id.endsWith('vite/client')) {
        //                 // Заменяем весь код клиента на пустую строку,
        //                 // что гарантирует его неисполнение и устранение таймаутов
        //                 return '/* HMR client intentionally disabled for Ultralight */';
        //             }
        //         }
        //     }
        // ]
        // define: {
        //     'process.env.NODE_ENV': JSON.stringify('production'),
        //     'import.meta.env.DEV': 'false', // Дополнительная мера для Vite
        // }
    },
    modules: ["nuxt-single-html", '@nuxt/ui-pro', '@pinia/nuxt',
        '@nuxtjs/i18n'],
    singleHtml: {
        enabled: true,
        deleteInlinedFiles: true,
        output: '[name].html'
    },
    css: ['~/assets/css/main.css'],
    alias: {
        'Wudgine': fileURLToPath(new URL('./app/Wudgine', import.meta.url)),
    },
    typescript: {
        tsConfig: {
            "compilerOptions": {
                // "module": "NodeNext",
                // "moduleResolution": "NodeNext",
                "allowImportingTsExtensions": true,
                "noEmit": true,
                "module": "NodeNext",
                "moduleResolution": "NodeNext"
            }
        }
    },

    app: {
        head: {
            // 💡💡💡 КЛЮЧЕВОЕ ИЗМЕНЕНИЕ 💡💡💡
            script: [
                {
                    type: 'importmap',
                    innerHTML: JSON.stringify({
                        imports: {
                            // Укажите здесь ВАШИ версии из package.json!
                            // "vue": "https://esm.sh/vue@3.4.21",
                            // "pinia": "https://esm.sh/pinia@2.1.7",
                            // "vue-router": "https://esm.sh/vue-router@4.3.0",
                            // Эта строка - "адресная книга" для браузера.
                            // Она говорит: "когда кто-то попросит 'vue', дай ему этот файл".
                            "vue": "https://esm.sh/vue@3.5.21" // Используем стабильную версию
                        }
                    })
                }
            ]
        }
    },
})