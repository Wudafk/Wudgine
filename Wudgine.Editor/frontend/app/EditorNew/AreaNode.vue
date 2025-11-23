<template>
  <div v-if="node" class="area-node">
    <template v-if="node.type === 'container'">
      <div
          class="area-container"
          :style="{
              flexDirection: node.splitDirection === 'vertical' ? 'column' : 'row',
          }"
      >
        <AreaNode
            :node="node.children[0]"
            :style="{
                flexGrow: node.splitPercentage,
                flexShrink: 0,
                flexBasis: '0',
                // ✅ ИСПОЛЬЗУЕМ СТОР ДЛЯ MIN_AREA_SIZE_PX
                minWidth: node.splitDirection === 'horizontal' ? `${appSettingsStore.minAreaSizePx}px` : '0',
                minHeight: node.splitDirection === 'vertical' ? `${appSettingsStore.minAreaSizePx}px` : '0',
            }"
            @contextmenu-on-divider="emit('contextmenu-on-divider', $event)"
            :split-active="splitActive"
            :split-direction="splitDirection"
        />

        <AreaDivider
            :direction="node.splitDirection"
            :container-id="node.id"
            @contextmenu.prevent="emit('contextmenu-on-divider', { event: $event, containerId: node.id })"
            :style="{
                // ✅ КЛЮЧЕВОЕ ИЗМЕНЕНИЕ: Flex Basis для разделителя
                flexBasis: `${appSettingsStore.splitterThicknessPx}px`,
                flexGrow: 0,
                flexShrink: 0,
            }"
        />

        <AreaNode
            :node="node.children[1]"
            :style="{
                flexGrow: 100 - node.splitPercentage,
                flexShrink: 0,
                flexBasis: '0',
                // ✅ ИСПОЛЬЗУЕМ СТОР ДЛЯ MIN_AREA_SIZE_PX
                minWidth: node.splitDirection === 'horizontal' ? `${appSettingsStore.minAreaSizePx}px` : '0',
                minHeight: node.splitDirection === 'vertical' ? `${appSettingsStore.minAreaSizePx}px` : '0',
            }"
            @contextmenu-on-divider="emit('contextmenu-on-divider', $event)"
            :split-active="splitActive"
            :split-direction="splitDirection"
        />
      </div>
    </template>

    <template v-else-if="node.type === 'quad-container'">
      <div
          class="quad-container-grid"
          :style="{
              // ✅ ИСПОЛЬЗУЕМ СТОР ДЛЯ ТОЛЩИНЫ В GRID LAYOUT
              gridTemplateColumns: `${node.percentageX}% ${appSettingsStore.splitterThicknessPx}px auto`,
              gridTemplateRows: `${node.percentageY}% ${appSettingsStore.splitterThicknessPx}px auto`,
          }"
      >
        <AreaNode
            :node="node.children[0]"
            style="grid-area: 1 / 1;"
            :split-active="splitActive"
            :split-direction="splitDirection"
            @contextmenu-on-divider="emit('contextmenu-on-divider', $event)"
        />

        <AreaNode
            :node="node.children[1]"
            style="grid-area: 1 / 3;"
            :split-active="splitActive"
            :split-direction="splitDirection"
            @contextmenu-on-divider="emit('contextmenu-on-divider', $event)"
        />

        <AreaNode
            :node="node.children[2]"
            style="grid-area: 3 / 1;"
            :split-active="splitActive"
            :split-direction="splitDirection"
            @contextmenu-on-divider="emit('contextmenu-on-divider', $event)"
        />

        <AreaNode
            :node="node.children[3]"
            style="grid-area: 3 / 3;"
            :split-active="splitActive"
            :split-direction="splitDirection"
            @contextmenu-on-divider="emit('contextmenu-on-divider', $event)"
        />

        <AreaDivider
            direction="vertical"
            :container-id="node.id"
            :is-quad-grid="true"
            style="grid-area: 2 / 1 / span 1 / span 3;"
            @contextmenu.prevent="emit('contextmenu-on-divider', { event: $event, containerId: node.id })"
            :is-center-hovered="isCenterHovered"
        />

        <AreaDivider
            direction="horizontal"
            :container-id="node.id"
            :is-quad-grid="true"
            style="grid-area: 1 / 2 / span 3 / span 1;"
            @contextmenu.prevent="emit('contextmenu-on-divider', { event: $event, containerId: node.id })"
            :is-center-hovered="isCenterHovered"
        />


        <QuadCenterHandle
            :container-id="node.id"
            :center-hovered="isCenterHovered"
            @update:center-hover="isCenterHovered = $event"
            style="grid-area: 2 / 2;"
        />
        <QuadEndCap direction="top" style="grid-area: 1 / 2; z-index: 12;" />
        <QuadEndCap direction="bottom" style="grid-area: 3 / 2; z-index: 12;" />
        <QuadEndCap direction="left" style="grid-area: 2 / 1; z-index: 12;" />
        <QuadEndCap direction="right" style="grid-area: 2 / 3; z-index: 12;" />

      </div>
    </template>

    <template v-else-if="node.type === 'leaf'">
      <EditorPlaceholder
          :node="node"
          :split-active="splitActive"
          :split-direction="splitDirection"
      />
    </template>
  </div>
</template>

<script setup>
import AreaDivider from "~/EditorNew/AreaDivider.vue";
import EditorPlaceholder from "~/EditorNew/EditorPlaceholder.vue";
import QuadCenterHandle from '~/EditorNew/icons/QuadCenterHandle.vue';
import QuadEndCap from '~/EditorNew/icons/QuadEndCap.vue';
import { useAppSettingsStore } from '~/stores/appSettings'; // <-- ИМПОРТ

const appSettingsStore = useAppSettingsStore(); // <-- ИНИЦИАЛИЗАЦИЯ

const isCenterHovered = ref(false);

defineProps({
  node: {
    type: Object,
    required: true,
  },
  // НАЧАЛО ИЗМЕНЕНИЙ: Определяем новые пропсы
  splitActive: {
    type: Boolean,
    default: false,
  },
  splitDirection: {
    type: String,
    default: null,
  },
  // КОНЕЦ ИЗМЕНЕНИЙ
});

const emit = defineEmits(['contextmenu-on-divider']);
</script>

<style scoped>
/* AreaNode.vue styles */
.area-node {
  width: 100%;
  height: 100%;
  //position: relative;
  overflow: hidden;

  /* Убедитесь, что AreaNode не использует flex-basis, если он сам не контейнер */
}

.quad-container-grid {
  display: grid;
  width: 100%;
  height: 100%;
  /* Мы используем 5px для разделителей в шаблоне Grid:
     grid-template-columns: X% 5px auto;
     grid-template-rows: Y% 5px auto;
  */

}
.quad-container-grid > .area-node {
  /* ЭТО ОБЯЗАТЕЛЬНО: Отключает неявные min-width/height: auto */
  min-width: 0;
  min-height: 0;

  /* Сбросьте любые хаки с margin или padding, которые могли остаться */
  margin: 0;
  padding: 0;

  /* Убедитесь, что нет конфликтов с box-sizing */
  box-sizing: border-box;
}
.quad-container-grid > *, .area-container > .area-node {
  /* ЭТО ОБЯЗАТЕЛЬНО: Позволяем элементам сжиматься, игнорируя min-content */
  min-width: 0;
  min-height: 0;

  box-sizing: border-box;
  padding: 0;
  margin: 0;
}

/* В AreaNode.vue стили разделителей не нужны, они будут в AreaDivider.vue */
.area-container {
  display: flex;
  width: 100%;
  height: 100%;
}

</style>