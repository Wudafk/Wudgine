// // plugins/web-component.client.ts
// import { createApp } from 'vue';
// import type { App as VueApp } from 'vue';
// import App from '~/app.vue';
// import { createRouter, createWebHashHistory } from 'vue-router';
//
// // Импортируем страницы
// import PageIndex from '~/pages/index.vue';
// import PageLol from '~/pages/lol.vue';
//
// const tagName = `plugin-viewport`;
//
// const routes = [
//     { path: '/', component: PageIndex },
//     { path: '/lol', component: PageLol },
// ];
//
// class NuxtAppElement extends HTMLElement {
//     private _app: VueApp | null = null;
//     private _props: any = {};
//     // Добавляем свойство для хранения ссылки на наш тег <style>
//     private _styleElement: HTMLStyleElement | null = null;
//
//     set editorApi(value: any) { this._props.editorApi = value; }
//     set pinia(value: any) { this._props.pinia = value; }
//     set router(value: any) { /* Игнорируем */ }
//     set hostComponents(value: any) { this._props.hostComponents = value; }
//
//     connectedCallback() {
//         // --- 💡 1. ВОЗВРАЩАЕМ ЛОГИКУ ВНЕДРЕНИЯ СТИЛЕЙ 💡 ---
//         // Создаем уникальный ID для нашего тега стилей, чтобы избежать дублирования
//         const styleId = `style-${tagName}`;
//         if (!document.getElementById(styleId)) {
//             this._styleElement = document.createElement('style');
//             this._styleElement.id = styleId;
//
//             // Собираем ВСЕ стили плагина: из App.vue, страниц и т.д.
//             const allStyles = [
//                 ...(App.styles || []),
//                 ...(PageIndex.styles || []),
//                 ...(PageLol.styles || []),
//             ];
//             this._styleElement.textContent = allStyles.join('\n');
//
//             // Добавляем стили в <head> основного документа
//             document.head.appendChild(this._styleElement);
//         }
//         // --- КОНЕЦ ИЗМЕНЕНИЯ ---
//
//         // Создаем и монтируем Vue-приложение (без Shadow DOM)
//         this._app = createApp(App);
//
//         // --- 💡 2. Регистрируем компоненты Хоста 💡 ---
//         if (this._props.hostComponents && typeof this._props.hostComponents === 'object') {
//             for (const name in this._props.hostComponents) {
//                 // Используем публичный метод app.component() для регистрации
//                 this._app.component(name, this._props.hostComponents[name]);
//             }
//         }
//         // --- КОНЕЦ ИЗМЕНЕНИЯ ---
//
//         if (this._props.pinia) this._app.use(this._props.pinia);
//         if (this._props.editorApi) this._app.provide('editorApi', this._props.editorApi);
//
//         const router = createRouter({
//             history: createWebHashHistory(),
//             routes,
//         });
//         this._app.use(router);
//
//         // Монтируем прямо в сам элемент, как и договаривались
//         this._app.mount(this);
//     }
//
//     disconnectedCallback() {
//         if (this._app) {
//             this._app.unmount();
//         }
//         // --- 💡 2. ДОБАВЛЯЕМ ОЧИСТКУ СТИЛЕЙ 💡 ---
//         // Когда плагин закрывается, убираем его стили из <head>, чтобы не засорять DOM.
//         if (this._styleElement) {
//             this._styleElement.remove();
//             this._styleElement = null;
//         }
//     }
// }
//
// if (!customElements.get(tagName)) {
//     customElements.define(tagName, NuxtAppElement);
// }
//
// export default () => {};