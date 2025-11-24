<template>
  <div>
    <div class="tabs">
      <UButton @click="createProject">
        Создать проект
      </UButton>
    </div>
    <h1>Основной UI Редактора</h1>
    <UInput></UInput>
    <UButton @click="createProject">
      Создать проект
    </UButton>
    <EditorList plugin-url="" />
  </div>
</template>

<script setup lang="ts">
import { ref } from 'vue';
import EditorList from "~/components/EditorList.vue";

onMounted(() => {
  // let qwe = window.ProjectApp.CreateProject;
})

function createProject() {
  window.ProjectApp.CreateProject();
}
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
.tabs {
  display: flex;
  flex-direction: row;
}
</style>