<!--<script setup lang="ts">-->
<!--import { computed } from 'vue';-->
<!--import { usePluginStore } from '~/stores/usePluginStore';-->
<!--import PluginWrapper from "~/Editor/PluginWrapper.vue"; // Ваш Pinia Store-->

<!--// 1. Получаем доступ к хранилищу-->
<!--const pluginStore = usePluginStore();-->

<!--// 2. Создаем реактивный computed, который отслеживает panels из Pinia-->
<!--// Любое изменение в pluginStore.panels немедленно вызовет перерисовку-->
<!--const activePanels = computed(() => pluginStore.panels);-->

<!--// Если вы используете более сложную логику, можно получить геттеры:-->
<!--// const layoutTree = computed(() => pluginStore.layoutTreeStructure);-->

<!--// Логика обработки событий (например, закрытие плагина через DOM Event)-->
<!--function handlePluginClose(event: CustomEvent) {-->
<!--  const pluginId = event.detail?.pluginId;-->
<!--  if (pluginId) {-->
<!--    pluginStore.removePanel(pluginId);-->
<!--  }-->
<!--}-->
<!--</script>-->

<!--<template>-->
<!--  <div class="flex h-screen w-screen bg-gray-800 p-0" @plugin-close="handlePluginClose">-->
<!--    <div-->
<!--        v-for="panel in activePanels"-->
<!--        :key="panel.id"-->
<!--        :style="{ width: `${panel.rect.width}px`, height: `${panel.rect.height}px`, left: `${panel.rect.x}px`, top: `${panel.rect.y}px` }"-->
<!--        class="relative m-0 flex-shrink-0 border border-gray-700 overflow-hidden"-->
<!--    >-->
<!--&lt;!&ndash;      panel : {{panel}}&ndash;&gt;-->
<!--      <PluginWrapper-->
<!--          :plugin-id="panel.id"-->
<!--          :plugin-script-url="panel.scriptUrl"-->
<!--      />-->
<!--    </div>-->

<!--    <div v-if="activePanels.length === 0" class="w-full h-full text-center text-gray-500 flex items-center justify-center">-->
<!--      No plugin panels open.-->
<!--    </div>-->
<!--  </div>-->
<!--</template>-->