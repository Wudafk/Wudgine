<script setup lang="ts">
import LayoutRenderer from './LayoutRenderer.vue';
import { useLayoutStore, type SplitContainer } from '~/stores/workspaceLayout.js';
import {WorkspaceMouseEvents} from "~/Editor/Layout/WorkspaceMouseEvents.js"; // Импортируем Store

const layoutStore = useLayoutStore();

// --- Обработка события изменения размера (мутация Store) ---
function handleUpdateRatio(node: SplitContainer, newRatio: number) {
  // В Store мы уже имеем реактивную ссылку на объект `node`
  // и можем вызвать экшен для его обновления.
  layoutStore.updateSplitRatio(node, newRatio);
  WorkspaceMouseEvents.Enable(workspace.value!);
}

const workspace = ref<HTMLElement>();

onMounted(() => {
  // WorkspaceMouseEvents.Enable(workspace.value!);
});
</script>

<template>
  <div ref="workspace" class="flex h-screen w-screen bg-gray-800 p-0">
    <LayoutRenderer
        :node="layoutStore.layoutTree"
        @update-ratio="handleUpdateRatio"
    />
  </div>
</template>