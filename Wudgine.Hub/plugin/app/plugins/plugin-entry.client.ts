// // plugins/plugin-entry.client.ts (Минимальный Тест Компонент - Режим отладки)
// // ЦЕЛЬ: Проверить, возможен ли вообще рендеринг Vue App в Web Component в данном окружении,
// // без конфликтующих Nuxt-зависимостей (Router/Pinia).
//
// import {
//     defineCustomElement,
//     defineComponent,
//     h,
//     createApp,
//     effectScope,
//     ref, // Добавляем ref для реактивности
//     onMounted // Добавляем onMounted для логирования
//     // Все Nuxt-зависимости (Router, Pinia, defineAsyncComponent) удалены/закомментированы для теста
// } from 'vue';
//
// const TAG_NAME = 'plugin-viewport';
//
// // Определяем интерфейс для сервисов, предоставляемых Хостом (не используются в этом тесте)
// interface HostServices {
//     router: any;
//     fetch: typeof globalThis.fetch;
//     pinia: any;
// }
//
// // Глобальное хранилище для экземпляров
// declare global {
//     interface Window {
//         __NUXT_HOST_SERVICES__?: HostServices;
//         __PLUGIN_APP_INSTANCES__: Map<Element, any>;
//     }
// }
// window.__PLUGIN_APP_INSTANCES__ = window.__PLUGIN_APP_INSTANCES__ || new Map();
//
//
// // --- МИНИМАЛЬНЫЙ ТЕСТОВЫЙ КОМПОНЕНТ (Заменяет PluginWrapper) ---
// const MinimalTestComponent = defineComponent({
//     setup() {
//         // Создаем локальную реактивную переменную Vue
//         const counter = ref(0);
//
//         onMounted(() => {
//             console.log("--- MinimalTestComponent mounted successfully! If this worked, the problem is in Nuxt/Pinia/Router configuration. ---");
//         });
//
//         // Возвращаем простой VNode с реактивностью
//         return () => h('div', {
//             style: 'padding: 20px; border: 3px dashed #FF5733; background: #FFE4E1; color: #333; height: 100%; box-sizing: border-box; display: flex; flex-direction: column; align-items: center; justify-content: center; font-family: sans-serif; border-radius: 8px;'
//         }, [
//             h('h1', { style: 'margin-bottom: 10px; color: #FF5733;' }, 'Plugin Test Component (Minimal)'),
//             h('p', { style: 'font-size: 1.2rem;' }, `Counter: ${counter.value}`),
//             h('button', {
//                 onClick: () => {
//                     // Проверяем, работает ли реактивность (если ошибка Rf(e._id).set(e) связана с реактивностью)
//                     counter.value++;
//                     console.log(`Counter incremented to: ${counter.value}`);
//                 },
//                 style: 'padding: 10px 20px; margin-top: 15px; background: #FF5733; color: white; border: none; border-radius: 6px; cursor: pointer; font-size: 1rem; transition: background 0.3s; box-shadow: 0 4px 6px rgba(0,0,0,0.1);'
//             }, 'Increment Counter')
//         ]);
//     }
// });
//
//
// const NuxtCustomElement = defineCustomElement(defineComponent({
//     props: {
//         pluginId: { type: String, required: true },
//     },
//
//     // Shadow DOM для изоляции стилей
//     shadow: { mode: 'open' },
//
//     setup(props) {
//         let appInstance: any = null; // Vue App instance
//         let scope: any = null; // Vue Effect Scope for cleaning up context
//
//         // Контейнер нужен, чтобы избежать конфликта контекста при повторном монтировании
//         const rootContainerId = `plugin-root-${props.pluginId}`;
//
//         // Функция для монтирования приложения (вызывается в connectedCallback)
//         const mountApp = async (rootElement: Element) => {
//             if (appInstance) return; // Уже смонтировано
//
//             // --- КЛЮЧЕВОЙ ШАГ 1: Создание Effect Scope для полной изоляции ---
//             scope = effectScope(true);
//
//             scope.run(() => {
//                 // --- СОЗДАНИЕ ЧИСТОГО VUE APP, ИСПОЛЬЗУЯ MinimalTestComponent ---
//                 // Запускаем createApp с минимальным компонентом.
//                 appInstance = createApp(MinimalTestComponent as any);
//
//                 // !!! В ТЕСТОВОМ РЕЖИМЕ МЫ ПОЛНОСТЬЮ ПРОПУСКАЕМ ИНЖЕКЦИЮ NUXT КОНТЕКСТА !!!
//                 // Цель - увидеть, сможет ли Vue App запуститься без Pinia/Router.
//                 console.log(`[Plugin ${props.pluginId}] Mounted using MINIMAL TEST component. NO NUXT CONTEXT INJECTED.`);
//
//                 // --- ОБЩАЯ ЧАСТЬ МОНТИРОВАНИЯ ---
//                 if (appInstance) {
//                     const mountTarget = rootElement.shadowRoot ? rootElement.shadowRoot.querySelector(`#${rootContainerId}`) : rootElement;
//                     if(mountTarget) {
//                         appInstance.mount(mountTarget);
//                         window.__PLUGIN_APP_INSTANCES__.set(rootElement, appInstance);
//                     } else {
//                         console.error(`[Plugin ${props.pluginId}] Mount target not found!`);
//                     }
//                 }
//             }); // End scope.run
//         };
//
//         return { rootContainerId, mountApp, scope };
//     },
//
//     // Vue Render function (создает контейнер)
//     render() {
//         return h('div', { id: this.rootContainerId, class: 'w-full h-full' });
//     },
//
//     // Lifecycle hook для монтирования
//     connectedCallback(this: any) {
//         // Используем setTimeout(0) для отсрочки монтирования
//         setTimeout(() => {
//             this.mountApp(this);
//         }, 0);
//     },
//
//     disconnectedCallback(this: any) {
//         const instance = window.__PLUGIN_APP_INSTANCES__.get(this);
//         if (instance) {
//             instance.unmount();
//             window.__PLUGIN_APP_INSTANCES__.delete(this);
//             console.log(`[Plugin ${this.pluginId}] Unmounted.`);
//         }
//         // Очищаем Effect Scope
//         if (this.scope) {
//             this.scope.stop();
//             console.log(`[Plugin ${this.pluginId}] Effect scope stopped.`);
//         }
//     }
// }));
//
//
// // --- ЭКСПОРТ ДЛЯ ХОСТА ---
// /**
//  * Регистрирует Web Component и возвращает имя тега.
//  */
// function registerWebComponent() {
//     if (!customElements.get(TAG_NAME)) {
//         customElements.define(TAG_NAME, NuxtCustomElement);
//         console.log(`[Nuxt Plugin] Custom Element <${TAG_NAME}> registered on host request.`);
//     }
//     return TAG_NAME;
// }
//
// // Экспорт для Rollup/Vite, чтобы хост мог получить эту функцию
// export default {
//     registerWebComponent
// };
