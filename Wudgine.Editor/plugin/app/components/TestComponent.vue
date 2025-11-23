<template>
  <div>
    Test Component
    <UButton>Test Button</UButton>
  </div>
</template>

<script setup lang="ts">
import { defineAsyncComponent, resolveComponent, computed } from 'vue';
const UButton = resolveComponent('UButton');
</script>

<style scoped>
button {
  padding: 24px 24px;
}
</style>