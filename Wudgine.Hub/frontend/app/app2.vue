<script setup>
// Здесь вы можете добавить логику компонента
// Например, реактивные переменные или функции
import { ref } from 'vue';

const message = ref('Привет, мир!');
</script>

<template>
  <div class="container">
    <h1>{{ message }}</h1>
    <button>Нажми меня</button>
  </div>
</template>

<style scoped>
.container {
  display: flex;
  flex-direction: column;
  align-items: center;
  margin-top: 50px;
  font-family: sans-serif;
  color: #333;
}
h1 {
  color: #42b983;
}
button {
  padding: 10px 20px;
  font-size: 16px;
  cursor: pointer;
}
</style>