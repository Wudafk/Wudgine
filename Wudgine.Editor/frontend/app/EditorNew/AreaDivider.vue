<template>
  <div
      :class="[
        'area-divider',
        direction,
        {
          'is-quad': props.isQuadGrid,
          'is-center-hovered': props.isCenterHovered,
          'is-resizing': isResizing,
          'has-transition': hasTransition // <-- ПРИМЕНЯЕМ НОВЫЙ КЛАСС
        }
      ]"
      @mousedown.left="startResize"
      @contextmenu="(e) => { e.preventDefault(); console.log('Divider Context Menu Fired'); emit('contextmenu-on-divider', { event: e, containerId: props.containerId }); }"

  ></div>
</template>

<script setup>
import { useWorkspaceLayoutStore } from '~/stores/workspaceLayout';

import { useAppSettingsStore } from '~/stores/appSettings'; // <-- ИМПОРТ

const appSettingsStore = useAppSettingsStore(); // <-- ИНИЦИАЛИЗАЦИЯ

const isResizing = ref(false); // <-- НОВОЕ СОСТОЯНИЕ ДЛЯ ОТСЛЕЖИВАНИЯ ЗАХВАТА

const hasTransition = computed(() => {
  // Плавность нужна всегда, кроме момента активного перетаскивания
  return !isResizing.value;
});

const emit = defineEmits(['contextmenu-on-divider']);

const props = defineProps({
  direction: {
    type: String,
    validator: (val) => ['vertical', 'horizontal'].includes(val),
    required: true,
  },
  containerId: {
    type: String,
    required: true,
  },
  // НОВЫЙ ПРОПС
  isQuadGrid: {
    type: Boolean,
    default: false,
  },
  isCenterHovered: {
    type: Boolean,
    default: false,
  }
});

const store = useWorkspaceLayoutStore();

const startResize = (startEvent) => {
  isResizing.value = true; // <-- НАЧАЛО ЗАХВАТА
  document.body.classList.add('is-dragging-splitter'); // <-- НОВЫЙ КЛАСС ДЛЯ БЛОКИРОВКИ HOVER


  startEvent.preventDefault();

  const containerElement = startEvent.target.parentElement;
  if (!containerElement) return;

  const workspaceElement = containerElement.closest('.workspace');
  if (!workspaceElement) return;

  const handleMouseMove = (moveEvent) => {
    let newPercentage;

    const currentParentRect = containerElement.getBoundingClientRect();
    const rootRect = workspaceElement.getBoundingClientRect();

    let totalSize;
    let delta;

    if (props.direction === 'horizontal') {

      const clientX = moveEvent.clientX - appSettingsStore.splitterThicknessPx/2;
      const totalWidth = currentParentRect.width;
      totalSize = currentParentRect.width;
      const deltaX = clientX - currentParentRect.left;
      delta = clientX - currentParentRect.left;
      newPercentage = totalWidth > 0 ? (deltaX / totalWidth) * 100 : 50;
    } else { // vertical
      const clientY = moveEvent.clientY - appSettingsStore.splitterThicknessPx/2

      const totalHeight = currentParentRect.height;
      totalSize = currentParentRect.height;

      const deltaY = clientY - currentParentRect.top;
      delta = clientY - currentParentRect.top;

      newPercentage = totalHeight > 0 ? (deltaY / totalHeight) * 100 : 50;
    }

    // 3. Вызываем НОВЫЙ или СТАРЫЙ экшен в зависимости от isQuadGrid
// Новое ветвление для Grid
    if (props.isQuadGrid) {
      let newPercentage;
      let totalSize;

      if (props.direction === 'horizontal') {
        const clientX = moveEvent.clientX - appSettingsStore.splitterThicknessPx/2;

        // Движение мыши для вертикального разделителя (меняет X%)
        totalSize = currentParentRect.width;
        const deltaX = clientX - currentParentRect.left;
        newPercentage = totalSize > 0 ? (deltaX / totalSize) * 100 : 50;

        store.updateQuadSplitPercentage(
            props.containerId,
            'x', // direction
            newPercentage,
            currentParentRect.width, // containerWidth
            currentParentRect.height, // containerHeight
            { width: rootRect.width, height: rootRect.height } // <-- ДОБАВЛЕНО
        );

      } else { // vertical (движение мыши для горизонтального разделителя, меняет Y%)
        const clientY = moveEvent.clientY - appSettingsStore.splitterThicknessPx/2;

        totalSize = currentParentRect.height;
        const deltaY = clientY - currentParentRect.top;
        newPercentage = totalSize > 0 ? (deltaY / totalSize) * 100 : 50;

        store.updateQuadSplitPercentage(
            props.containerId,
            'y', // direction
            newPercentage,
            currentParentRect.width, // containerWidth
            currentParentRect.height, // containerHeight
            { width: rootRect.width, height: rootRect.height } // <-- ДОБАВЛЕНО
        );
      }

    } else {
      const resizableSize = totalSize - appSettingsStore.splitterThicknessPx;

      newPercentage = resizableSize > 0 ? (delta / resizableSize) * 100 : 50;

      // Обычное Flexbox разделение
      store.updateSplitPercentage(
          props.containerId,
          newPercentage,
          { width: currentParentRect.width, height: currentParentRect.height },
          { width: rootRect.width, height: rootRect.height }
      );
    }
  };

  const handleMouseUp = () => {
    document.removeEventListener('mousemove', handleMouseMove);
    document.removeEventListener('mouseup', handleMouseUp);
    document.body.style.cursor = 'default';

    isResizing.value = false; // <-- КОНЕЦ ЗАХВАТА
    document.body.classList.remove('is-dragging-splitter'); // <-- УДАЛЕНИЕ КЛАССА
  };

  document.addEventListener('mousemove', handleMouseMove);
  document.addEventListener('mouseup', handleMouseUp);
  document.body.style.cursor = props.direction === 'horizontal' ? 'col-resize' : 'row-resize';
};
</script>


<style scoped>
/* Основной контейнер разделителя */
.area-divider {
  background-color: var(--splitter-bg-color);
  flex-shrink: 0;
  position: relative;
  z-index: 10; /* Z-Index 10 должен быть достаточным */
}

/* Вертикальный разделитель (область захвата 5px по ширине) */
.area-divider.horizontal,
.area-divider.horizontal.is-resizing {
  width: var(--splitter-thickness);
  height: 100%;
  cursor: col-resize;
}

/* Горизонтальный разделитель (область захвата 5px по высоте) */
.area-divider.vertical,
.area-divider.vertical.is-resizing {
  width: 100%;
  height: var(--splitter-thickness);
  cursor: row-resize;
}

/* --- ВИДИМАЯ ЛИНИЯ ::before (Присутствует всегда, но цвет меняется) --- */

.area-divider::before {
  content: '';
  position: absolute;
  /* Цвет по умолчанию (тонкий, серый, как "неактивная" линия Blender) */
  background-color: var(--splitter-hover-animation-from-fg-color);
  /* Центрируем псевдоэлемент */
  top: 50%;
  left: 50%;
  transform: translate(-50%, -50%);
  z-index: 1; /* Должен быть ниже, чем сам area-divider, но выше фона */
}

.area-divider.has-transition::before {
  transition: all var(--splitter-transition-speed) ease-in-out;
}

/* Размеры линии для горизонтального разделителя (вертикальная линия) */
.area-divider.horizontal::before {
  width: 0px; /* Тонкая линия по умолчанию */
  height: 100%;
}

/* Размеры линии для вертикального разделителя (горизонтальная линия) */
.area-divider.vertical::before {
  width: 100%;
  height: 0px; /* Тонкая линия по умолчанию */
}

/* --- ЭФФЕКТ НАВЕДЕНИЯ (HOVER) --- */

/* Опционально: Визуальное выделение области клика */
.area-divider:hover,
.area-divider.is-center-hovered,
.area-divider.is-resizing {
  z-index: 11;
  /* Мы можем изменить background-color самого area-divider, чтобы показать область клика */
}

.area-divider:hover::before,
.area-divider.is-center-hovered::before,
.area-divider.is-resizing::before {
  background-color: var(--splitter-hover-animation-to-fg-color) !important;
}

/* 3. АКТИВНЫЕ СОСТОЯНИЯ (Для толщины) */

/* Горизонтальный разделитель (вертикальная линия) */
.area-divider.horizontal:hover::before,
.area-divider.horizontal.is-center-hovered::before,
.area-divider.horizontal.is-resizing::before {
  width: var(--splitter-thickness) !important; /* <-- ДОБАВЛЕНО !important */
}

/* Вертикальный разделитель (горизонтальная линия) */
.area-divider.vertical:hover::before,
.area-divider.vertical.is-center-hovered::before,
.area-divider.vertical.is-resizing::before {
  height: var(--splitter-thickness) !important; /* <-- ДОБАВЛЕНО !important */
}
</style>