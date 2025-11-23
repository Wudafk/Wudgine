<script setup lang="ts">
import { ref, onMounted, computed, watch, onUnmounted } from 'vue';
import PluginWrapper from "~/Editor/PluginWrapper.vue";

// --- 1. Пропсы и Состояние ---

const props = defineProps<{
  windowId: string;
  // pluginScriptUrl: string; // URL Dev-модуля (http://...) ИЛИ Prod-бандла (file://...)
}>();

</script>

<template>
  <div class="h-full w-full relative">
    <PluginWrapper plugin-id="Viewport" plugin-script-url="http://localhost:33001"/>
  </div>
</template>