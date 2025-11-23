<template>
  <div class="plugin-container">
    <h4>Плагин Viewport</h4>
    <p>Этот текст и кнопка должны быть видны и стилизованы.</p>

    <component :is="components.UButton" color="primary" variant="solid" @click="e">
      Кнопка из плагина 2
    </component>
    <UButton color="primary" variant="solid" @click="handleClick">
      Кнопка из плагина
    </UButton>
  </div>
</template>

<script setup lang="ts">
import { getCurrentInstance } from 'vue';
const props = defineProps(['components']);
function handleClick() {
  alert('Кнопка в плагине нажата!');
}
// !!! КЛЮЧЕВОЙ ШАГ: ЛОКАЛЬНАЯ РЕГИСТРАЦИЯ ИЗ ПРОПСОВ !!!
// Получаем текущий экземпляр компонента (app.vue плагина)
const instance = getCurrentInstance();

if (instance && props.components.UButton) {
  // Регистрируем компонент UButton локально, используя объект из пропсов.
  // Это переопределит сбой resolveComponent.
  if (!(instance as any).components) {
    (instance as any).components = {};
  }

  // 2. Теперь безопасно присваиваем
  (instance as any).components.UButton = props.components.UButton;
}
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
</style>