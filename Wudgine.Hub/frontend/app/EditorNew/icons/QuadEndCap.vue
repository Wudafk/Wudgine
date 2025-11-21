<template>
  <div :class="['end-cap-handle', direction]">
    <div class="end-cap-group handle-1">
      <div class="stem"></div>
      <div class="bar"></div>
    </div>
    <div class="end-cap-group handle-2">
      <div class="stem"></div>
      <div class="bar"></div>
    </div>
  </div>
</template>

<script setup>
defineProps({
  direction: {
    type: String,
    required: true,
    // Указываем, в какую сторону "смотрит" ножка "Т"
    validator: (val) => ['top', 'bottom', 'left', 'right'].includes(val),
  },
});
</script>

/* QuadEndCap.vue - Финальный и рабочий код стилей (ИСПРАВЛЕННОЕ ВРАЩЕНИЕ) */
<style scoped>
/* ... (Flexbox настройки остаются верными: space-between, align-items: center) ... */

.end-cap-handle {
  width: 100%;
  height: 100%;
  position: relative;
  display: flex;
  pointer-events: none;
  z-index: 4;
}

/* 1. Настройка Flexbox (ОСТАВЛЯЕМ БЕЗ ИЗМЕНЕНИЙ) */
.end-cap-handle.top, .end-cap-handle.bottom {
  flex-direction: column; /* Распределение по высоте */
  justify-content: space-between;
  align-items: center;
}

.end-cap-handle.left, .end-cap-handle.right {
  flex-direction: row; /* Распределение по ширине */
  justify-content: space-between;
  align-items: center;
}


/* 2. Стили для отдельных групп T-образного индикатора (ОСТАВЛЯЕМ БЕЗ ИЗМЕНЕНИЙ) */
.end-cap-group {
  width: 4px;
  height: 4px;
  position: relative;
  flex-shrink: 0;
}

/* 3. СПЕЦИФИЧЕСКОЕ ВРАЩЕНИЕ для каждой из двух иконок (ИСПРАВЛЕННАЯ ЛОГИКА) */

/* --- TOP & BOTTOM (Вертикальный разделитель): T смотрит ВВЕРХ и ВНИЗ --- */
/* (Вертикальный разделитель разделяет верхнюю и нижнюю панели) */
.end-cap-handle.top .handle-1, .end-cap-handle.bottom .handle-1 {
  transform: rotate(180deg); /* Вверх */
}
.end-cap-handle.top .handle-2, .end-cap-handle.bottom .handle-2 {
  transform: rotate(0deg); /* Вниз */
}

/* --- LEFT & RIGHT (Горизонтальный разделитель): T смотрит ВЛЕВО и ВПРАВО --- */
/* (Горизонтальный разделитель разделяет левую и правую панели) */
.end-cap-handle.left .handle-1, .end-cap-handle.right .handle-1 {
  transform: rotate(90deg); /* Левый */
}
.end-cap-handle.left .handle-2, .end-cap-handle.right .handle-2 {
  transform: rotate(270deg); /* Правый */
}


/* ... (Стили .stem и .bar остаются без изменений) ... */
.stem, .bar {
  //background-color: #55aaff;
  background-color: gray;
  position: absolute;
}

.stem {
  width: 1px;
  height: 3px;
  top: 50%;
  left: 50%;
  transform: translate(-50%, -100%);
}

.bar {
  width: 3px;
  height: 1px;
  top: 50%;
  left: 50%;
  transform: translate(-50%, -50%);
}
</style>