<script setup lang="ts">
import {computed} from 'vue';
import {useWorkspaceStore} from '~/stores/useWorkspaceStore';
import PluginWrapper from "~/Editor/PluginWrapper.vue";
import Workspace from "~/Editor/Layout/Workspace.vue"; // Ваш Pinia Store

// 1. Получаем доступ к хранилищу
const workspaceStore = useWorkspaceStore();

// 2. Создаем реактивный computed, который отслеживает panels из Pinia
// Любое изменение в pluginStore.panels немедленно вызовет перерисовку
const activeWorkspaces = computed(() => workspaceStore.workspaces);

// Если вы используете более сложную логику, можно получить геттеры:
// const layoutTree = computed(() => pluginStore.layoutTreeStructure);

// // Логика обработки событий (например, закрытие плагина через DOM Event)
function handleWorkspaceClose(event: CustomEvent) {
  // const pluginId = event.detail?.pluginId;
  // if (pluginId) {
  //   pluginStore.removePanel(pluginId);
  // }
}
</script>

<template>
  <div class="flex h-screen w-screen bg-gray-800 p-0" @workspace-close="handleWorkspaceClose">
<!--    :style="{ width: `${panel.rect.width}px`, height: `${panel.rect.height}px`, left: `${panel.rect.x}px`, top: `${panel.rect.y}px` }"-->

    <div
        v-for="panel in activeWorkspaces"
        :key="panel.id"
        class="relative m-0 flex-shrink-0 border border-gray-700 overflow-hidden"
    >
      <!--      panel : {{panel}}-->
      <Workspace
          :plugin-id="panel.id"
          :plugin-script-url="panel.scriptUrl"
      />
    </div>

    <div v-if="activeWorkspaces.length === 0"
         class="w-full h-full text-center text-gray-500 flex items-center justify-center">
      No workspaces open.
    </div>
  </div>
</template>