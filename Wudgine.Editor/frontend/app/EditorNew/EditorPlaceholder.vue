<template>
  <div
      class="editor-placeholder"
      :data-node-id="node.id"
      @mousemove="handleMouseMove"
      @mouseleave="handleMouseLeave"
      :style="{
          // ✅ ПРИМЕНЯЕМ РЕАКТИВНЫЙ РАЗМЕР ИЗ СТОРА
          minWidth: `${appSettingsStore.minAreaSizePx}px`,
          minHeight: `${appSettingsStore.minAreaSizePx}px`,
      }"
  >
    <div class="header">
      <select v-model="selectedEditorType" @change="onTypeChange">
        <option v-for="type in editorTypes" :key="type" :value="type">
          {{ type }}
        </option>
      </select>
    </div>
    <div class="content">
      {{ node.editorType }}
    </div>

    <template v-if="splitActive && isMouseOver">
      <div
          v-if="splitDirection === 'horizontal' || splitDirection === 'quad'"
          class="split-preview-line-local horizontal"
          :style="{ left: `${lineX}px` }"
      ></div>
      <div
          v-if="splitDirection === 'vertical' || splitDirection === 'quad'"
          class="split-preview-line-local vertical"
          :style="{ top: `${lineY}px` }"
      ></div>
    </template>
  </div>
</template>

<script setup>
import { ref } from 'vue';
import { useWorkspaceLayoutStore } from '~/stores/workspaceLayout';

import { useAppSettingsStore } from '~/stores/appSettings'; // ✅ НОВЫЙ ИМПОРТ

const appSettingsStore = useAppSettingsStore(); // ✅ ИНИЦИАЛИЗАЦИЯ


const props = defineProps({
  node: {
    type: Object,
    required: true
  },
  // НАЧАЛО ИЗМЕНЕНИЙ: Принимаем новые пропсы
  splitActive: {
    type: Boolean,
    default: false,
  },
  splitDirection: {
    type: String,
    default: null,
  }
  // КОНЕЦ ИЗМЕНЕНИЙ
});

const store = useWorkspaceLayoutStore();
const editorTypes = ['3D Viewport', 'Properties', 'Outliner', 'Timeline', 'Shader Editor'];
const selectedEditorType = ref(props.node.editorType);

const onTypeChange = () => {
  store.changeEditorType(props.node.id, selectedEditorType.value);
};

// --- НАЧАЛО ИЗМЕНЕНИЙ: Локальное состояние для линий ---
const isMouseOver = ref(false);
const lineX = ref(0);
const lineY = ref(0);

const handleMouseMove = (event) => {
  // Мышь вошла в компонент
  isMouseOver.value = true;
  // Если режим активен, обновляем локальные координаты линии
  // event.offsetX/Y дает координаты относительно текущего элемента!
  if (props.splitActive) {
    const clientX = event.clientX - appSettingsStore.splitterThicknessPx/2;
    const clientY = event.clientY - appSettingsStore.splitterThicknessPx/2;
    const rect = event.currentTarget.getBoundingClientRect(); // Rect EditorPlaceholder
    lineX.value = clientX - rect.left;
    lineY.value = clientY - rect.top;
  }
};

const handleMouseLeave = () => {
  // Мышь покинула компонент, скрываем линию
  isMouseOver.value = false;
};
// --- КОНЕЦ ИЗМЕНЕНИЙ ---
</script>

<style scoped>
.editor-placeholder {
  width: 100%;
  height: 100%;
  background-color: #333;
  color: white;
  display: flex;
  flex-direction: column;
  //border: 1px solid #222;
  //border: none; /* УДАЛИТЬ или обнулить */
  //outline: 1px solid #222;
  box-sizing: border-box;
  position: relative; /* ВАЖНО: для позиционирования дочерних линий */

  /* --- КРИТИЧЕСКОЕ ИСПРАВЛЕНИЕ ДЛЯ ПРЕДОТВРАЩЕНИЯ СЖАТИЯ В 0 --- */
  /*min-width: 64px;*/
  /*min-height: 64px;*/
  flex-shrink: 0; /* Гарантируем, что этот элемент не будет сжиматься */
}
.header {
  background-color: #444;
  padding: 4px;
  flex-shrink: 0;
  /* Делаем header невосприимчивым к событиям мыши, чтобы они "прошли" на родителя */
  pointer-events: none;
}
.header > select {
  /* Но select должен быть кликабельным */
  pointer-events: auto;
}
select {
  background-color: #555;
  color: white;
  border: none;
}
.content {
  flex-grow: 1;
  display: grid;
  place-items: center;
  font-size: 1.5rem;
  user-select: none;
}

/* --- НАЧАЛО ИЗМЕНЕНИЙ: Стили для локальных линий --- */
.split-preview-line-local {
  position: absolute;
  background-color: var(--preview-splitter-fg-color);
  z-index: 10;
  pointer-events: none; /* Линии не должны перехватывать клики */
}
.split-preview-line-local.horizontal {
  top: 0;
  width: var(--preview-splitter-thickness);
  height: 100%; /* 100% от высоты родителя (.editor-placeholder) */
}
.split-preview-line-local.vertical {
  left: 0;
  height: var(--preview-splitter-thickness);
  width: 100%; /* 100% от ширины родителя (.editor-placeholder) */
}
/* --- КОНЕЦ ИЗМЕНЕНИЙ --- */
</style>