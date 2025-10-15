import { defineStore } from 'pinia';
import { ref } from 'vue';

export const useAppSettingsStore = defineStore('appSettings', () => {
    const dprFactor = ref(1);
    // НОВЫЙ МЕТОД: для установки DPR из JS
    function setDprFactor(factor: number) {
        dprFactor.value = factor;
        document.documentElement.style.setProperty('--dpr-factor', factor);
    }

    // --- Параметры разделителей (CSS и JS) ---
    // Базовая толщина разделителя в пикселях (используется как Flex Basis и в стилях)
    const splitterThicknessPxRaw = ref(7);
    const previewSplitterThicknessPxRaw = ref(7);

    const splitterThicknessPx = computed(() => {
        return splitterThicknessPxRaw.value * dprFactor.value;
    });

    const previewSplitterThicknessPx = computed(() => {
        return previewSplitterThicknessPxRaw.value * dprFactor.value;
    });

    // Цвет фона линии разделителя
    const previewSplitterFgColor = ref('rgba(0,120,212, 0.5)'); // Серый

    // Цвет фона линии разделителя
    const splitterBgColor = ref('rgba(22,22,22, 1)'); // Серый

    // Цвет выделения (hover) линии разделителя в начале анимации
    const splitterHoverAnimationFromFgColor = ref('rgba(102,160,253, 0.1)'); // Серый

    // Цвет выделения (hover) линии разделителя в конце анимации
    const splitterHoverAnimationToFgColor = ref('rgba(102,160,253, 1)');

    // Скорость анимации hover в секундах (для CSS transition)
    const splitterTransitionSpeedS = ref(0.15);

    // --- Параметры логики (Только JS) ---
    // Минимальный размер области в пикселях (заменяет константу 64px)
    const minAreaSizePx = ref(64);

    return {
        splitterThicknessPx,
        previewSplitterThicknessPx,
        previewSplitterFgColor,
        splitterBgColor,
        splitterHoverAnimationFromFgColor,
        splitterHoverAnimationToFgColor,
        splitterTransitionSpeedS,
        minAreaSizePx,
        setDprFactor,
    };
});