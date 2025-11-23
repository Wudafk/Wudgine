<script setup lang="ts">
import { computed } from 'vue';
import { type LayoutNode, type SplitContainer, useLayoutStore } from '~/stores/workspaceLayout.ts'; // Используем Store
import Resize from './Resize.vue';
import Window from './Window.vue';
// Рекурсивный импорт:
import LayoutRenderer from './LayoutRenderer.vue';


const props = defineProps<{
  node: LayoutNode;
}>();

const parentRef = ref<HTMLElement>();
const parentSize = ref(0); // Ширина или высота в пикселях

onMounted(() => {
  updateParentSize();
  // В реальной жизни здесь нужен ResizeObserver, чтобы ловить изменение размеров браузера/других панелей
});

function updateParentSize() {
  const el = parentRef.value;
  if (el && props.node.type === 'SPLIT') {
    if (props.node.direction === 'horizontal') {
      // Берем ширину для горизонтального разделения
      parentSize.value = el.offsetWidth;
    } else {
      // Берем высоту для вертикального разделения
      parentSize.value = el.offsetHeight;
    }
  }
}

// --- Эмиты для отправки события Store'у ---
// Мы эмитим уникальный ID или саму ноду, чтобы Store знал, что обновить.
const emit = defineEmits<{
  (e: 'update-ratio', node: SplitContainer, newRatio: number): void;
}>();


const isSplit = computed(() => props.node.type === 'SPLIT');

const containerClasses = computed(() => {
  if (isSplit.value && props.node.type === 'SPLIT' && props.node.direction === 'horizontal') {
    return 'flex-row';
  }
  if (isSplit.value && props.node.type === 'SPLIT' && props.node.direction === 'vertical') {
    return 'flex-col';
  }
  return '';
});

// --- Обработка изменения размера (Эмит) ---

function handleResize(newRatio: number) {
  // ВНИМАНИЕ: Мы используем `emit` для передачи данных наверх!
  // Ассерт (as SplitContainer) нужен, потому что мы внутри `v-else` (т.е. знаем, что это SPLIT).
  emit('update-ratio', props.node as SplitContainer, newRatio);
}

// ВНИМАНИЕ: В `v-for` мы должны слушать событие от дочерних элементов
// и ре-эмитить его наверх до тех пор, пока оно не дойдет до корневого компонента.
function handleChildUpdateRatio(node: SplitContainer, newRatio: number) {
  emit('update-ratio', node, newRatio);
}

</script>

<template>
  <div class="flex flex-grow overflow-hidden" :class="containerClasses">

    <template v-if="!isSplit">
      <div class="flex-grow w-full h-full border border-gray-600">
        <Window :window-id="(props.node as WindowNode).id" :title="(props.node as WindowNode).title" />
      </div>
    </template>

    <template v-else>
      <div
          v-for="(childNode, index) in (props.node as SplitContainer).children"
          :key="index"
          class="flex-shrink-0 relative overflow-hidden"
          :style="{
            [props.node.direction === 'horizontal' ? 'width' : 'height']:
              `${(index === 0 ? props.node.ratio : (1 - props.node.ratio)) * 100}%`
          }"
      >
        <LayoutRenderer :node="childNode" @update-ratio="handleChildUpdateRatio" />

        <template v-if="index === 0">
          <Resize
              :horizontal="props.node.direction === 'horizontal'"
              :vertical="props.node.direction === 'vertical'"

              :current-ratio="props.node.ratio"
          :parent-size="parentSize"
          @resize="handleResize"

          class="absolute z-10 bg-gray-600 hover:bg-yellow-500 transition-colors"
          :class="{
          }"
          />
        </template>
      </div>
    </template>
  </div>
</template>