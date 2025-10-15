<template>
  <div class="app-container"
       :style="{
          '--splitter-thickness': `${appSettingsStore.splitterThicknessPx}px`,
          '--preview-splitter-thickness': `${appSettingsStore.previewSplitterThicknessPx}px`,
          '--preview-splitter-fg-color': appSettingsStore.previewSplitterFgColor,
          '--splitter-bg-color': appSettingsStore.splitterBgColor,
          '--splitter-hover-animation-from-fg-color': appSettingsStore.splitterHoverAnimationFromFgColor,
          '--splitter-hover-animation-to-fg-color': appSettingsStore.splitterHoverAnimationToFgColor,
          '--splitter-transition-speed': `${appSettingsStore.splitterTransitionSpeedS}s`,
      }"
  >
    <WorkspaceTabs />
    <div ref="workspaceElement" class="workspace" @mousemove="handleGlobalMouseMove" @click="handleGlobalClick" @contextmenu="handleGlobalRightClick">
      <div v-if="store.isLoading" class="loading">Loading...</div>
      <AreaNode
          v-else-if="store.activeLayout"
          :key="store.activeWorkspaceName"
          :node="store.activeLayout"
          @contextmenu-on-divider="showDividerContextMenu"
          :split-active="splitPreview.active"
          :split-direction="splitPreview.direction"
      />
      <div v-else class="loading">No active workspace</div>

      <AppContextMenu ref="contextMenu" @select="handleContextMenuSelect" />

    </div>
  </div>
</template>

<script setup>
import { ref, onMounted, nextTick } from 'vue';
import { useWorkspaceLayoutStore } from '~/stores/workspaceLayout';
import AppContextMenu from "~/EditorNew/AppContextMenu.vue";
import AreaNode from "~/EditorNew/AreaNode.vue";
import WorkspaceTabs from "~/EditorNew/WorkspaceTabs.vue";

import { useAppSettingsStore } from '~/stores/appSettings.ts'; // Импорт нового стора

// ... (существующие импорты) ...

const appSettingsStore = useAppSettingsStore(); // Инициализация стора

const store = useWorkspaceLayoutStore();
const workspaceElement = ref(null); // <-- ДОБАВЛЕНО: Референс на Workspace
const contextMenu = ref(null);

// ИЗМЕНЕНО: оставляем только самое необходимое
const splitPreview = ref({
  active: false,
  direction: null,
});

onMounted(() => {
  store.loadLayouts();
});

const cancelAllModes = () => {
  splitPreview.value.active = false;
}

const handleGlobalRightClick = (e) => {
  if (splitPreview.value.active) {
    e.preventDefault();
    cancelAllModes();
  }
}

const showDividerContextMenu = ({ event, containerId }) => {
  if (!event) return;

  // 2. ОТЛАДКА: Убедитесь, что эта функция вызывается
  console.log('Показываем контекстное меню для разделителя:', containerId);

  const menuItems = [
    { label: 'Shade _Smooth', action: 'shade-smooth' },
    { label: 'Shade _Auto Smooth', action: 'shade-auto-smooth' },
    { label: 'Shade _Flat', action: 'shade-flat' },
    { separator: true },
    { label: 'Copy Objects', action: 'copy', icon: '📋', shortcut: '⌘ C' },
    { label: 'Paste Objects', action: 'paste', icon: '↳', shortcut: '⌘ V', disabled: true },
    { label: 'Duplicate Objects', action: 'duplicate', icon: '❏', shortcut: '⇧ D' },
    { separator: true },
    {
      label: 'Parent',
      submenu: [
        { label: 'Object', action: 'parent-object', shortcut: '⌘ P' },
        { label: 'Clear Parent', action: 'parent-clear', shortcut: '⌥ P' },
      ]
    },
    { separator: true },
    { label: 'Delete', action: 'delete', icon: '❌', shortcut: 'X' },
  ];

// contextMenu.value - это ref на наш AppContextMenu.vue
  // Его метод show был "открыт" через defineExpose
  contextMenu.value.show(event, menuItems, { containerId });

  // event.stopPropagation() теперь не так критичен, т.к. наш composable делает это сам,
  // но лучше оставить для надежности.
  event.stopPropagation();
};

const handleContextMenuSelect = ({ action, data }) => {
  // data содержит { containerId }
  console.log(`Action: ${action}`, data);

  if (action.startsWith('split-')) {
    startSplitMode(action.split('-')[1]);
  } else if (action === 'join') {
    console.log("Join action triggered for container:", data.containerId);
  } else if (action.startsWith('change-type-')) {
    const newType = action.replace('change-type-', '');
    console.log(`Change area type for container ${data.containerId} to ${newType}`);
    // Здесь вы бы вызвали метод из store для смены типа окна
    // store.changeEditorType(data.nodeId, newType); // <-- Пример
  }
};

const startSplitMode = (direction) => {
  nextTick(() => {
    splitPreview.value.active = true;
    splitPreview.value.direction = direction;
  });
};

// ИЗМЕНЕНО: Глобальный mousemove теперь не нужен для отрисовки,
// но может понадобиться в будущем. Пока оставляем пустым, чтобы не сломать @mousemove.
const handleGlobalMouseMove = (event) => {
  // if (splitPreview.value.active) { ... }
};

const handleGlobalClick = (event) => {
  if (splitPreview.value.active) {
    commitSplit(event);
  }

};


const commitSplit = (event) => {
  if (!splitPreview.value.active) return;

  const targetElement = document.elementFromPoint(event.clientX, event.clientY);
  if (!targetElement || !workspaceElement.value) {
    console.error("Workspace element not found for global size calculation.");
    cancelAllModes();
    return;
  }

  const leafElement = targetElement.closest('.editor-placeholder');

  if (leafElement && leafElement.dataset.nodeId) {
    const targetNodeId = leafElement.dataset.nodeId;
    const rect = leafElement.getBoundingClientRect();
    const globalRect = workspaceElement.value.getBoundingClientRect();

    const clientX = event.clientX - appSettingsStore.splitterThicknessPx/2+1;
    const clientY = event.clientY - appSettingsStore.splitterThicknessPx/2+1;

    const deltaX = clientX - rect.left;
    const deltaY = clientY - rect.top;

    const MIN_AREA_SIZE_PX = appSettingsStore.minAreaSizePx;
    console.log(`[commitSplit] НАМЕРЕНИЕ: direction="${splitPreview.value.direction}", MIN_AREA_SIZE_PX=${MIN_AREA_SIZE_PX}`);
    console.log(`[commitSplit] НАМЕРЕНИЕ: direction="${splitPreview.value.direction}", appSettingsStore.minAreaSizePx=${appSettingsStore.minAreaSizePx}`);

    const minPixelOffsetX = MIN_AREA_SIZE_PX;
    const maxPixelOffsetX = rect.width - MIN_AREA_SIZE_PX;
    const minPixelOffsetY = MIN_AREA_SIZE_PX;
    const maxPixelOffsetY = rect.height - MIN_AREA_SIZE_PX;

    const clampedDeltaX = Math.max(minPixelOffsetX, Math.min(deltaX, maxPixelOffsetX));
    const clampedDeltaY = Math.max(minPixelOffsetY, Math.min(deltaY, maxPixelOffsetY));

    const rootRect = { width: globalRect.width, height: globalRect.height };

    if (splitPreview.value.direction === 'quad') {
      if (rect.width < MIN_AREA_SIZE_PX * 2 || rect.height < MIN_AREA_SIZE_PX * 2) {
        cancelAllModes();
        return;
      }
      const percentageX = (clampedDeltaX / rect.width) * 100;
      const percentageY = (clampedDeltaY / rect.height) * 100;
      store.quadSplitNode(targetNodeId, percentageX, percentageY, rootRect);

    } else if (splitPreview.value.direction === 'horizontal') {
      // ✅ ЭТО БЛОК ДЛЯ ГОРИЗОНТАЛЬНОГО РАЗДЕЛЕНИЯ (лево/право)
      const percentage = (clampedDeltaX / rect.width) * 100;
      // УБЕДИТЕСЬ, ЧТО ВТОРОЙ АРГУМЕНТ - ЭТО ДИНАМИЧЕСКОЕ ЗНАЧЕНИЕ, А НЕ 'vertical'
      // --- ДОБАВЬТЕ ЭТУ СТРОКУ ---
      console.log(`[commitSplit] НАМЕРЕНИЕ: direction="${splitPreview.value.direction}", percentage=${percentage}`);
      console.log(`2 [commitSplit] НАМЕРЕНИЕ: direction="${splitPreview.value.direction}", clampedDeltaX=${clampedDeltaX}`);

      store.splitNode(
          targetNodeId,
          splitPreview.value.direction, // <-- ПРАВИЛЬНО
          percentage,
          rootRect
      );

    } else { // vertical
      // ✅ ЭТО БЛОК ДЛЯ ВЕРТИКАЛЬНОГО РАЗДЕЛЕНИЯ (верх/низ)
      const percentage = (clampedDeltaY / rect.height) * 100;
      // УБЕДИТЕСЬ, ЧТО ВТОРОЙ АРГУМЕНТ - ЭТО ДИНАМИЧЕСКОЕ ЗНАЧЕНИЕ, А НЕ 'horizontal'
      // --- И ЭТУ СТРОКУ ---
      console.log(`[commitSplit] НАМЕРЕНИЕ: direction="${splitPreview.value.direction}", percentage=${percentage}`);
      console.log(`2 [commitSplit] НАМЕРЕНИЕ: direction="${splitPreview.value.direction}", clampedDeltaY=${clampedDeltaY}`);

      store.splitNode(
          targetNodeId,
          splitPreview.value.direction, // <-- ПРАВИЛЬНО
          percentage,
          rootRect
      );
    }
  }

  cancelAllModes();
};

const setWorkspaceSize = (size) => {
  if (workspaceElement.value) {
    size.width = workspaceElement.value.clientWidth;
    size.height = workspaceElement.value.clientHeight;
    // Мы будем вызывать метод store.setGlobalWorkspaceSize() из AreaDivider
    // для передачи актуальных размеров.
  }
}

</script>

<style>
/* УДАЛЯЕМ стили для глобальных .split-preview-line, они больше не нужны */
.app-container {
  display: flex;
  flex-direction: column;
  height: 100vh;
  width: 100vw;
}
.workspace {
  flex-grow: 1;
  position: relative;
  overflow: hidden;
  cursor: default;
}
.loading {
  color: white;
  font-size: 2rem;
  display: grid;
  place-items: center;
  height: 100%;
}
</style>