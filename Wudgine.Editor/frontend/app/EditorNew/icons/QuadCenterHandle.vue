<template>
  <div
      :class="['quad-center-handle', { 'is-resizing': isResizing }]"
      @mousedown.left.prevent="startResize"
      @mouseenter="!isResizing && emit('update:center-hover', true)"
      @mouseleave="!isResizing && emit('update:center-hover', false)"
  >
  </div>
</template>

<script setup>
import { useWorkspaceLayoutStore } from '~/stores/workspaceLayout';

import { useAppSettingsStore } from '~/stores/appSettings'; // <-- ИМПОРТ

const appSettingsStore = useAppSettingsStore(); // <-- ИНИЦИАЛИЗАЦИЯ

const emit = defineEmits(['update:center-hover']);

const props = defineProps({
  containerId: {
    type: String,
    required: true,
  },
});

const store = useWorkspaceLayoutStore();
const isResizing = ref(false); // <-- НОВОЕ СОСТОЯНИЕ ДЛЯ ОТСЛЕЖИВАНИЯ ЗАХВАТА

const startResize = (startEvent) => {
  startEvent.preventDefault();

  isResizing.value = true; // <-- НАЧАЛО ЗАХВАТА
  document.body.classList.add('is-dragging-splitter'); // <-- АКТИВАЦИЯ ГЛОБАЛЬНОГО БЛОКИРАТОРА

  emit('update:center-hover', true);

  const containerElement = startEvent.target.parentElement;
  if (!containerElement) return;

  const workspaceElement = containerElement.closest('.workspace');
  if (!workspaceElement) return;

  const handleMouseMove = (moveEvent) => {
    const currentParentRect = containerElement.getBoundingClientRect();
    const rootRect = workspaceElement.getBoundingClientRect();

    const clientX = moveEvent.clientX - appSettingsStore.splitterThicknessPx/2+1;
    const clientY = moveEvent.clientY - appSettingsStore.splitterThicknessPx/2+1;

    // Рассчитываем смещение мыши относительно контейнера
    const deltaX = clientX - currentParentRect.left;
    const deltaY = clientY - currentParentRect.top;

    // Конвертируем смещение в проценты
    const newPercentageX = currentParentRect.width > 0 ? (deltaX / currentParentRect.width) * 100 : 50;
    const newPercentageY = currentParentRect.height > 0 ? (deltaY / currentParentRect.height) * 100 : 50;

    store.updateQuadSplitCenter(
        props.containerId,
        newPercentageX,
        newPercentageY,
        { width: rootRect.width, height: rootRect.height }
    );
  };

  const handleMouseUp = () => {
    document.removeEventListener('mousemove', handleMouseMove);
    document.removeEventListener('mouseup', handleMouseUp);
    document.body.style.cursor = 'default';

    isResizing.value = false; // <-- КОНЕЦ ЗАХВАТА
    document.body.classList.remove('is-dragging-splitter'); // <-- ДЕАКТИВАЦИЯ ГЛОБАЛЬНОГО БЛОКИРАТОРА
    emit('update:center-hover', false);
  };

  document.addEventListener('mousemove', handleMouseMove);
  document.addEventListener('mouseup', handleMouseUp);
  document.body.style.cursor = 'move'; // или 'crosshair'
};
</script>


<style scoped>
.quad-center-handle {
  /* Позиционируем элемент точно в центре его родительской ячейки grid */
  position: relative;
  top: 50%;
  left: 50%;
  transform: translate(-50%, -50%);

  /* Фактическая область для клика и наведения */
  width: var(--splitter-thickness);
  height: var(--splitter-thickness);

  /* Высокий Z-индекс, чтобы гарантировать, что он находится поверх всех
     4-х соседних AreaDivider, но сам ничего не перекрывает линиями. */
  z-index: 12;
  cursor: move;

  /* Опционально: Визуальная точка, чтобы показать, где находится хэндл */
  /* Небольшой темный квадрат в центре */
  background-color: transparent;
  border: 1px solid #000;
  border-radius: 1px;

  /* Удаляем все псевдоэлементы (::before, ::after) отсюда! */
}

/* Опциональный hover: можно просто изменить цвет центральной точки */
.quad-center-handle:hover {
  background-color: var(--splitter-hover-animation-from-fg-color); /* Цвет при наведении */
}
.quad-center-handle.is-resizing  {
  /* Если у вас есть hover-стили, продублируйте их здесь.
     Например, если вы используете border/background для выделения: */
  /* background-color: #55aaff; */

  background-color: var(--splitter-hover-animation-from-fg-color); /* Цвет при наведении */
}
</style>