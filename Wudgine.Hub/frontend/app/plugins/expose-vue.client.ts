// [host-project]/plugins/global-components.client.ts

import { UButton, UCard } from '#components';

export default defineNuxtPlugin(nuxtApp => {
    // 1. Глобальная регистрация Vue (уже есть, но не сработала для resolveComponent)
    nuxtApp.vueApp.component('UButton', UButton);
    // ...

    // 2. !!! КЛЮЧЕВОЕ ИЗМЕНЕНИЕ: ВЫСТАВЛЕНИЕ В window !!!
    if (process.client) {
        // Делаем компонент UButton доступным по имени в глобальной области
        (window as any)['UButton'] = UButton;

        // Также часто полезно выставить сам фреймворк Vue (или его основные функции)
        const vue = nuxtApp.vueApp._context.provides[Symbol.for('vue-devtools-global-hook')]?.app?.vue;
        if (vue) {
            (window as any).Vue = vue;
        }
    }
})