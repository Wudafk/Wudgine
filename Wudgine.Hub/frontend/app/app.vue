<template>
  <div>
    <h1>Основной UI Редактора</h1>
    <UButton @click="isPluginVisible = !isPluginVisible">
      {{ isPluginVisible ? 'Закрыть плагин Viewport' : 'Открыть плагин Viewport' }}
    </UButton>

    <hr />

    <ClientOnly>
<!--      scriptUrl="http://localhost:3001/plugin_viewport.js"-->
      <PluginLoader
          v-if="isPluginVisible"
          scriptUrl="http://localhost:3001/plugin_viewport.js"
          cssUrl="http://localhost:3001/plugin_viewport.css"
          pluginTagName="Viewport"
      />
    </ClientOnly>

<!--        <UButton to="/lol" icon="i-lucide-rocket" size="md" color="primary" variant="solid">to lol</UButton>-->
  </div>
</template>

<script setup lang="ts">
import { ref } from 'vue';
import PluginLoader from '~/components/PluginLoader.vue';

const isPluginVisible = ref(false);
</script>

<style>
/* Стили Хоста */
body {
  background: #1e1e1e;
  color: #eee;
  font-family: sans-serif;
  /*padding: 2rem;*/
}
button {
  /*padding: 10px 15px;*/
  /*font-size: 16px;*/
  cursor: pointer;
}
hr {
  margin: 20px 0;
  border-color: #555;
}
</style>