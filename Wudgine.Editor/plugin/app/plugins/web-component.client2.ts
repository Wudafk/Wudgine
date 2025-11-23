// plugins/web-component.client.ts
import { createApp } from 'vue';
import type { App as VueApp } from 'vue';
import App from '~/app.vue'; // Убедитесь, что путь к вашему App.vue правильный
import { createRouter, createWebHashHistory } from 'vue-router'; // 1. Импортируем из vue-router

const tagName = `plugin-viewport`;

// 2. Вручную импортируем наши страницы
import PageIndex from '~/pages/index.vue';
import PageLol from '~/pages/lol.vue';

// 3. Определяем маршруты для внутреннего роутера плагина
const routes = [
    { path: '/', component: PageIndex },
    { path: '/lol', component: PageLol },
];

class NuxtAppElement extends HTMLElement {
    private _app: VueApp | null = null;
    private _props: any = {};

    // Определяем свойства для получения данных от Хоста
    set editorApi(value: any) { this._props.editorApi = value; }
    set pinia(value: any) { this._props.pinia = value; }
    set router(value: any) { this._props.router = value; }

    // Метод, вызываемый при добавлении элемента на страницу
    connectedCallback() {
        const shadowRoot = this.attachShadow({ mode: 'open' });

        // 💡💡💡 КЛЮЧЕВОЕ ИЗМЕНЕНИЕ: ВНЕДРЕНИЕ СТИЛЕЙ 💡💡💡
        // Плагин Vite/Vue при сборке с опцией customElement:true
        // добавляет свойство .styles к объекту компонента.
        // @ts-ignore - TypeScript может не знать об этом свойстве
        // if (App.styles && Array.isArray(App.styles)) {
        //     const style = document.createElement('style');
        //     style.textContent = App.styles.join('\n');
        //     shadowRoot.appendChild(style);
        //     console.log('✅ Стили плагина успешно внедрены в Shadow DOM.');
        // }
        // // 💡💡💡 КОНЕЦ ИЗМЕНЕНИЯ 💡💡💡

        // --- 💡 2. СОБИРАЕМ И ВНЕДРЯЕМ ВСЕ СТИЛИ 💡 ---
        const style = document.createElement('style');

        // Собираем стили из App.vue и всех импортированных страниц в один массив
        const allStyles = [
            ...(App.styles || []),
            ...(PageIndex.styles || []),
            ...(PageLol.styles || []),
        ];

        style.textContent = allStyles.join('\n');
        shadowRoot.appendChild(style);
        // --- КОНЕЦ ИЗМЕНЕНИЯ ---

        // Создаем контейнер для монтирования Vue
        const appContainer = document.createElement('div');
        shadowRoot.appendChild(appContainer);

        // Создаем и монтируем Vue-приложение (эта часть остается без изменений)
        this._app = createApp(App);

        if (this._props.pinia) this._app.use(this._props.pinia);
        // if (this._props.router) this._app.use(this._props.router);
        if (this._props.editorApi) this._app.provide('editorApi', this._props.editorApi);

        // --- 💡 ИНИЦИАЛИЗАЦИЯ РОУТЕРА 💡 ---
        // 4. Создаем экземпляр роутера
        const router = createRouter({
            // Используем Hash-режим, чтобы не менять URL Хоста
            history: createWebHashHistory(),
            routes,
        });

        // 5. "Устанавливаем" роутер в наше внутреннее Vue-приложение
        this._app.use(router);
        // --- КОНЕЦ ИНИЦИАЛИЗАЦИИ ---

        this._app.mount(appContainer);
    }

    // Метод очистки при удалении элемента
    disconnectedCallback() {
        if (this._app) {
            this._app.unmount();
        }
    }
}

// Регистрируем наш кастомный элемент
if (!customElements.get(tagName)) {
    customElements.define(tagName, NuxtAppElement);
}

export default () => {};