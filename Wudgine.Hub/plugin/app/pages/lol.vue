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
</script>

<template>
  <div class="inspector-plugin">
    <h3>Object Inspector</h3>

    <nav>
<!--      <router-link to="/">Главная</router-link>-->
<!--      <router-link to="/lol">Настройки</router-link>-->
    </nav>
    <UButton to="/" icon="i-lucide-rocket" size="md" color="primary" variant="solid">to index</UButton>
    <div v-if="loading">Loading scene...</div>
    <ul v-else>
      <li v-for="obj in sceneObjects" :key="obj.id" @click="select(obj.id)">
        {{ obj.name }}
      </li>
    </ul>
    <p v-if="selectedObject">Selected: <strong>{{ selectedObject.name }}</strong></p>
  </div>
</template>

<style>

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