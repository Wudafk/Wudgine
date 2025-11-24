<template>
  <div class="plugin-container">
    <div v-if="isLoading" class="loading-overlay">Loading Plugin...</div>
    <div v-show="!isLoading" ref="pluginRoot" class="plugin-content">
    </div>
  </div>
</template>

<script setup lang="ts">
import { ref, onMounted, watch } from 'vue';

const props = defineProps<{
  pluginUrl: string; // URL к .html файлу плагина
}>();

const pluginRoot = ref<HTMLElement | null>(null);
const isLoading = ref(true);

// Функция для загрузки и инициализации плагина
async function loadAndInitializePlugin(url: string) {
  console.log("-1 load url = ", url)

  if (!pluginRoot.value) return;

  isLoading.value = true;

  console.log("2 load url = ", url)

  // 1. Очищаем контейнер
  pluginRoot.value.innerHTML = '';
  // TODO: Здесь же нужно удалять старые стили и скрипты, если плагин перезагружается

  try {
    // 2. Загружаем HTML плагина как текст
    const response = await fetch(url);
    if (!response.ok) throw new Error(`Failed to fetch plugin: ${response.statusText}`);
    const htmlText = await response.text();
    console.log("3 load url = ", url)

    // 3. Парсим HTML
    const parser = new DOMParser();
    const pluginDoc = parser.parseFromString(htmlText, 'text/html');

    // 4. Внедряем стили
    pluginDoc.querySelectorAll('style').forEach(style => {
      document.head.appendChild(style.cloneNode(true));
    });

    // 5. Внедряем HTML-содержимое
    const pluginAppContainer = pluginDoc.body.querySelector('#nuxt-plugin-app'); // Используем наш уникальный ID
    if (pluginAppContainer) {
      pluginRoot.value.appendChild(pluginAppContainer.cloneNode(true));
    }
    console.log("4 load url = ", url)

    // 6. Выполняем скрипты
    // Важно выполнять их последовательно!
    const scripts = pluginDoc.querySelectorAll('script');
    console.log("4-1 load scripts = ", scripts)

    for (const script of scripts) {
      console.log("4-2 load scripts = ", scripts)

      await executeScript(script);
      console.log("4-3 load scripts = ", scripts)

    }
    console.log("5 load url = ", url)

  } catch (error) {
    console.error('Error loading plugin:', error);
    if(pluginRoot.value) pluginRoot.value.innerHTML = '<p style="color: red;">Failed to load plugin.</p>';
  } finally {
    console.log("3 load url = ", url)

    isLoading.value = false;
  }
}

// Безопасный способ выполнить скрипт
// Внутри компонента PluginWrapper.vue

function executeScript(scriptElement: HTMLScriptElement): Promise<void> {
  return new Promise((resolve, reject) => {
    const newScript = document.createElement('script');

    // Копируем все атрибуты (type, defer, etc.)
    for (const attr of scriptElement.attributes) {
      newScript.setAttribute(attr.name, attr.value);
    }
    // Копируем сам код скрипта
    newScript.textContent = scriptElement.textContent;

    // 💡 КЛЮЧЕВОЕ ИЗМЕНЕНИЕ
    // Если у скрипта есть 'src', он внешний — ждем onload.
    if (scriptElement.src) {
      newScript.onload = () => {
        console.log(`✅ External script loaded: ${scriptElement.src}`);
        // Удаляем тег после успешной загрузки, чтобы не засорять DOM
        newScript.remove();
        resolve();
      };
      newScript.onerror = (error) => {
        console.error(`❌ Error loading script: ${scriptElement.src}`, error);
        newScript.remove();
        reject(error);
      };

      document.head.appendChild(newScript);
    } else {
      // Если 'src' нет, скрипт встраиваемый (inline). Он выполняется СИНХРОННО.
      try {
        console.log('Executing inline script...');
        // Просто добавляем его в DOM для выполнения
        document.head.appendChild(newScript);
        // Сразу же удаляем
        newScript.remove();
        // И сразу же резолвим Promise, не дожидаясь событий
        resolve();
      } catch (error) {
        console.error('❌ Error executing inline script:', error);
        newScript.remove();
        reject(error);
      }
    }
  });
}

onMounted(() => {
  console.log("props.pluginUrl = ", props.pluginUrl)
  if (props.pluginUrl) {
    loadAndInitializePlugin(props.pluginUrl);
  }
});

// Перезагрузка при смене URL
watch(() => props.pluginUrl, (newUrl) => {
  if (newUrl) {
    loadAndInitializePlugin(newUrl);
  }
});
</script>

<style scoped>
.plugin-container {
  position: relative;
  border: 1px solid #ccc;
  min-height: 200px;
  background: #f0f0f0;
}
.loading-overlay {
  display: flex;
  justify-content: center;
  align-items: center;
  height: 100%;
}
.plugin-content {
  /* Стили для самого контента, если нужны */
}
</style>