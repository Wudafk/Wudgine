<template>
  <div class="plugin-container">
    <UButton id="qwe" color="primary" variant="solid" @click="handleClick">
      Кнопка из плагина 33
    </UButton>
    <TestComponent/>
    <lol2></lol2>
  </div>
</template>

<script setup lang="ts">
// import { UButton, UCard, UInput } from '#components';
// import PluginUButton from "./components/PluginUButton.vue"
import lol2 from './pages/lol2.vue';
import { defineAsyncComponent, resolveComponent, computed } from 'vue';
const UButton = resolveComponent('UButton');
import { getCurrentInstance } from 'vue';
import TestComponent from "~/components/TestComponent.vue";
const props = defineProps(['components']);
// if (!props.components) {
//
// }
// const comps = {
//   UButton
// }
function handleClick() {
  alert('Кнопка в плагине нажата!');
}
// !!! КЛЮЧЕВОЙ ШАГ: ЛОКАЛЬНАЯ РЕГИСТРАЦИЯ ИЗ ПРОПСОВ !!!
// Получаем текущий экземпляр компонента (app.vue плагина)
// const instance = getCurrentInstance();
// instance?.appContext.app.component('UButton', UButton)
// if (instance && props.components?.UButton) {
//   // Регистрируем компонент UButton локально, используя объект из пропсов.
//   // Это переопределит сбой resolveComponent.
//   if (!(instance as any).components) {
//     (instance as any).components = {};
//   }
//
//   // 2. Теперь безопасно присваиваем
//   (instance as any).components.UButton = props.components.UButton;
// }
// onMounted(() => {
//   console.log("(instance as any).components = ", (instance as any).components)
// })
</script>

<style scoped>
/* Scoped стили будут работать и не сломают Хост */
.plugin-container {
  border: 1px solid #555;
  background-color: #333;
  padding: 1rem;
  border-radius: 8px;
  display: flex;
  flex-direction: column;
  gap: 10px;
}
h4 {
  color: #00dc82; /* Уникальный цвет для плагина */
}

#qwe {
  padding: 24px 24px!important;
}
</style>