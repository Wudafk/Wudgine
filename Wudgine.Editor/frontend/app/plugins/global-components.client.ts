// [host-project]/plugins/global-components.client.ts

// 1. Импортируем все компоненты, которые мы хотим сделать доступными для плагинов
import { UButton, UCard, UApp, UInput } from '#components';

export default defineNuxtPlugin(nuxtApp => {
    // // 2. Используем официальный метод app.component() для глобальной регистрации
    // // Это делает компоненты доступными для ЛЮБОГО компонента, отрендеренного этим приложением,
    // // включая наши динамически загруженные плагины.
    // nuxtApp.vueApp.component('UButton', UButton);
    // nuxtApp.vueApp.component('UCard', UCard);
    // nuxtApp.vueApp.component('UApp', UApp);
    // nuxtApp.vueApp.component('UInput', UInput);
    // // Добавьте сюда любые другие компоненты по мере необходимости
    //
    // if (process.client) {
    //     (window as any)['UButton'] = UButton;
    // }
})