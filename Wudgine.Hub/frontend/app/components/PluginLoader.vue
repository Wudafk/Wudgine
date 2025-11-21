<script setup lang="ts">
import {defineAsyncComponent, onMounted, ref, resolveComponent} from 'vue';

const props = defineProps({
  scriptUrl: { type: String, required: true }, // e.g., '/dist/plugin-viewport.js'
  cssUrl: { type: String, required: true },    // e.g., '/dist/plugin-viewport.css'
});

const isCssLoaded = ref(false);

onMounted(() => {
  // 1. Загрузка CSS-файла
  const link = document.createElement('link');
  link.rel = 'stylesheet';
  link.href = props.cssUrl;
  link.onload = () => {
    isCssLoaded.value = true;
  };
  document.head.appendChild(link);
});

// 2. Асинхронная загрузка JS-компонента
const DynamicPluginComponent = defineAsyncComponent({
  loader: () => import(/* @vite-ignore */ props.scriptUrl).then(module => module.default),
  loadingComponent: { template: '<div>Загрузка...</div>' },
  errorComponent: { template: '<div>Ошибка загрузки.</div>' },
});


const UButtonComponent = ref<any>(null);

onMounted(() => {
  // Получаем компонент только после монтирования, когда Nuxt его инициализировал
  UButtonComponent.value = resolveComponent('UButton');
});

const componentsToPass = computed(() => ({
  UButton: UButtonComponent.value,
  // ...
}));
</script>

<template>
  <div class="plugin-wrapper">
    <DynamicPluginComponent v-if="isCssLoaded" :components="componentsToPass || {}" />
    <div v-else>Загрузка стилей...</div>
  </div>
</template>