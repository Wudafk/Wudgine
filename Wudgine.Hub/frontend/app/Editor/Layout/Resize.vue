<script setup lang="ts">
import { ref, onUnmounted } from 'vue';

const props = defineProps<{
  horizontal: boolean; // Изменение ширины (вертикальный разделитель)
  vertical: boolean;   // Изменение высоты (горизонтальный разделитель)
}>();

const emit = defineEmits<{
  // Эмитим смещение в пикселях
  (e: 'move', delta: number): void;
}>();

// --- Внутреннее состояние ---
let startPosition = ref(0); // Начальная координата (clientX или clientY)

/**
 * 1. Обработчик начала перетаскивания (MouseDown)
 */
function onBeginResize(e: MouseEvent) {
  e.preventDefault();

  // Определяем начальную координату
  startPosition.value = props.horizontal ? e.clientX : e.clientY;

  window.addEventListener('mousemove', onMoveResize);
  window.addEventListener('mouseup', onEndResize);
}

/**
 * 2. Обработчик движения мыши (MouseMove)
 */
function onMoveResize(e: MouseEvent) {
  const currentPosition = props.horizontal ? e.clientX : e.clientY;
  const delta = currentPosition - startPosition.value;

  // Эмитируем смещение в пикселях
  emit('move', delta);

  // Важно: обновляем startPosition, чтобы следующие движения были относительными 
  // к последнему положению, а не к началу клика.
  startPosition.value = currentPosition;
}

/**
 * 3. Обработчик конца перетаскивания (MouseUp)
 */
function onEndResize() {
  window.removeEventListener('mousemove', onMoveResize);
  window.removeEventListener('mouseup', onEndResize);
}

onUnmounted(() => {
  onEndResize();
});

</script>

<template>
  <div @mousedown="onBeginResize">
    <slot></slot>
    qwe
  </div>
</template>