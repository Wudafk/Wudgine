<script setup lang="ts">

import { ref, onMounted } from 'vue';


// Определяем типы для API
interface SceneObject {
  id: string;
  name: string;
}

interface EditorAPI {
  getSceneState: () => Promise<{ objects: SceneObject[] }>;
  selectObject: (id: string) => Promise<SceneObject>;
}

// Получаем доступ к API
const editorAPI = (window as any).editorAPI as EditorAPI;

const sceneObjects = ref<SceneObject[]>([]);
const selectedObject = ref<SceneObject | null>(null);
const loading = ref(true);

onMounted(async () => {
  if (!editorAPI) {
    console.error("Editor API not found!");
    return;
  }
  const state = await editorAPI.getSceneState();
  sceneObjects.value = state.objects;
  loading.value = false;
});

async function select(id: string) {
  selectedObject.value = await editorAPI.selectObject(id);
}

function handleClick() {
  alert('Кнопка в плагине нажата!');
}
import { defineAsyncComponent, resolveComponent, computed } from 'vue';

const UButton = resolveComponent('UButton');

</script>

<template>
  <div class="inspector-plugin">

    <h4>Плагин Viewport</h4>
    <p>Этот текст и кнопка должны быть видны и стилизованы.</p>

<!--    <component :is="components?.UButton" color="primary" variant="solid">-->
<!--      Кнопка из плагина 2-->
<!--    </component>-->
    <UButton color="primary" variant="solid" @click="handleClick">
      Кнопка из плагина 1
    </UButton>
    <!--    components: {{components}}-->
<!--    <PluginUButton :components="components" color="primary" variant="solid" @click="handleClick">-->
<!--      Кнопка из плагина 3-->
<!--    </PluginUButton>-->
    ===laaaaal
  </div>
</template>

<style scoped>

/* Scoped стили не будут конфликтовать с Хостом */
.inspector-plugin {
  font-family: sans-serif;
  padding: 1rem;
  background-color: #2d2d2d;
  color: white;
  border-radius: 8px;
}
ul {
  list-style: none;
  padding: 0;
}
li {
  padding: 8px;
  cursor: pointer;
  border-bottom: 1px solid #444;
}
li:hover {
  background-color: #555;
}
</style>