<script setup lang="ts">
import { onMounted, ref, inject } from 'vue';

// Определяем пропсы, которые передает враппер хоста
// const props = defineProps<{
//   pluginId: string;
// }>();

const pluginId = inject<string>('pluginId', 'UNKNOWN_PLUGIN_ID'); // Читаем ID, который инжектируем ниже

const assetName = ref('default_cube');

onMounted(() => {
  console.log(`Plugin ${pluginId} initialized.`);

  // Прямой доступ к AppCore, инжектированному C++ (поскольку это Light DOM)
  // if (window.AppCore) {
  //   window.AppCore.logToEngine(`Plugin ${props.pluginId} is ready.`);
  // }
});

// Пример вызова C++
function loadAsset() {
  // if (window.AppCore) {
  //   window.AppCore.loadAsset(assetName.value);
  // }
}

// Пример отправки события хосту
function requestClose() {
  // Отправка DOM-события вверх по дереву DOM
  const closeEvent = new CustomEvent('plugin-close', {
    bubbles: true,
    composed: false, // Не проходит через Shadow DOM (которого здесь нет)
    detail: { pluginId: pluginId }
  });
  // $el ссылается на корневой тег Web Component
  document.dispatchEvent(closeEvent);
}

</script>

<template>
  <UCard :ui="{ body: { padding: 'p-4' } }">
    <template #header>
      <h3 class="text-lg font-bold">🛠️ {{ pluginId }}</h3>
    </template>

    <UInput v-model="assetName" placeholder="Asset Name" class="mb-3" />
    <div class="flex space-x-2">
      <UButton @click="loadAsset" icon="i-heroicons-globe-alt">
        L2oad Asset via C++ API
      </UButton>
      <UButton @click="requestClose" color="red" variant="outline" icon="i-heroicons-x-mark">
        Close Panel
      </UButton>
    </div>
  </UCard>
</template>

<style>
/* Стили здесь будут ПРИМЕНЕНЫ к хосту, так как Shadow DOM не используется.
  Используйте очень специфичные классы, чтобы избежать конфликтов.
*/
.u-card h3 {
  color: #3b82f6; /* Пример: Переопределение цвета заголовка */
}
</style>