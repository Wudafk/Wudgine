<script setup lang="ts">
import { ref, onMounted, computed, watch, onUnmounted } from 'vue';

// --- 1. Пропсы и Состояние ---

const props = defineProps<{
  pluginId: string;
  pluginScriptUrl: string; // URL Dev-модуля (http://...) ИЛИ Prod-бандла (file://...)
}>();

const container = ref<HTMLElement | null>(null);
const isLoaded = ref(false);

// Имя тега всегда в нижнем регистре для Custom Element (Prod Mode)
const pluginTagName = computed(() => `plugin-${props.pluginId.toLowerCase()}`);
// Определяем режим по протоколу
// const isDevModeUrl = computed(() => props.pluginScriptUrl.startsWith('http'));
const isDevModeUrl = computed(() => !props.pluginScriptUrl.endsWith('.js'));

// --- 2. ГЛАВНЫЙ МЕХАНИЗМ ЗАГРУЗКИ ---

async function initializePlugin() {
  try {
    if (isDevModeUrl.value) {
      // РЕЖИМ DEV: ИСПОЛЬЗУЕМ IFRAME для изоляции контекста
      console.log(`[Plugin Host]: Loading Dev Module via IFrame: ${props.pluginScriptUrl}`);

      insertIFrame(); // 1. Создаем и вставляем IFrame
      setupIFrameCommunication(); // 2. Настраиваем мост PostMessage
      isLoaded.value = true;

    } else {
      try {
        // 1. Динамический импорт бандла
        // Это загружает файл и возвращает его экспорты.
        const moduleExports = await import(props.pluginScriptUrl);
        console.log("props.pluginScriptUrl:", props.pluginScriptUrl);
        console.log("moduleExports.default:", moduleExports.default);

        // 2. Вызываем экспортированную функцию
        // (Мы экспортировали объект { registerWebComponent: fn } по умолчанию)
        moduleExports.default.registerWebComponent(pluginTagName.value);

        isLoaded.value = true;
        insertCustomElement();
      } catch (error) {
        console.error("Failed to load and register Nuxt Web Component:", error);
      }
    }

  } catch (error) {
    // Отображение ошибки в случае неудачной загрузки или регистрации
    const errorMessage = `Failed to load plugin (${isDevModeUrl.value ? 'Dev' : 'Prod'}): ${(error as Error).message}`;
    console.error(errorMessage, error);

    if (container.value) {
      container.value.innerHTML = `<div class="p-4 text-red-500 bg-red-900/20">ERROR: ${errorMessage}</div>`;
    }
  }
}

// --- 3. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ (Prod Mode) ---

// Измененная функция loadScriptPromise
function loadScriptPromise(url: string, tagName: string): Promise<void> {
  return new Promise((resolve, reject) => {
    // ... (стандартная логика создания script элемента) ...
    const script = document.createElement('script');
    script.src = url;
    script.type = 'module';
    script.async = true;

    // Проверяем, был ли бандл уже загружен и зарегистрирована ли функция
    if (window.registerWebComponent) {
      window.registerWebComponent(tagName);
      return resolve();
    }

    script.onload = () => {
      // !!! КЛЮЧЕВОЙ ШАГ: Вызываем экспортированную функцию !!!
      if (window.registerWebComponent) {
        window.registerWebComponent(tagName);
        resolve();
      } else {
        reject(new Error("Script loaded, but registerWebComponent function not found."));
      }
    };
    script.onerror = () => reject(new Error(`Failed to load script from: ${url}`));

    document.head.appendChild(script);
  });
}

function waitForCustomElementRegistration(tagName: string): Promise<void> {
  // ... (логика ожидания регистрации остается без изменений) ...
  if (customElements.get(tagName)) {
    return Promise.resolve();
  }

  return new Promise((resolve, reject) => {
    let attempts = 0;
    const maxAttempts = 50;

    const interval = setInterval(() => {
      if (customElements.get(tagName)) {
        clearInterval(interval);
        resolve();
      } else if (attempts++ >= maxAttempts) {
        clearInterval(interval);
        reject(new Error(`Custom Element <${tagName}> failed to register after 5 seconds.`));
      }
    }, 100);
  });
}

function insertCustomElement() {
  // ... (логика вставки Custom Element остается без изменений) ...
  if (!container.value) return;

  if (!customElements.get(pluginTagName.value)) {
    console.error(`Attempted to insert Custom Element <${pluginTagName.value}> but it was not found in registry.`);
    return;
  }

  container.value.innerHTML = '';
  const element = document.createElement(pluginTagName.value);

  (element as any).pluginId = props.pluginId;

  container.value.appendChild(element);
  console.log(`[Plugin Host]: Custom Element <${pluginTagName.value}> inserted.`);
}


// --- 4. НОВЫЕ ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ (Dev Mode) ---

/**
 * DEV: Вставка IFrame для полной изоляции контекста.
 */
function insertIFrame() {
  if (!container.value) return;

  container.value.innerHTML = '';
  const iframe = document.createElement('iframe');

  // Передача pluginId через URL Query, чтобы плагин знал свой ID (для usePluginHost)
  const url = new URL(props.pluginScriptUrl);
  url.searchParams.set('pluginId', props.pluginId);

  iframe.src = url.toString();
  iframe.style.width = '100%';
  iframe.style.height = '100%';
  iframe.style.border = 'none';
  iframe.style.overflow = 'auto';
  iframe.id = `plugin-iframe-${props.pluginId}`;
  iframe.name = props.pluginId;

  container.value.appendChild(iframe);
}

/**
 * DEV: Настройка моста PostMessage для коммуникации IFrame <-> Хост.
 */
function setupIFrameCommunication() {
  // Добавляем слушателя событий от IFrame
  window.addEventListener('message', handleMessageEvent);
}

/**
 * Обработчик сообщений от IFrame (плагина).
 */
const handleMessageEvent = (event: MessageEvent) => {
  const data = event.data;

  // Проверяем, что сообщение предназначено именно для нашего плагина
  if (data && data.pluginId === props.pluginId) {

    if (data.type === 'nativeCall') {
      // Плагин вызывает C++ API (через usePluginHost -> postMessage)

      // Мы вызываем глобальный JS-прокси хоста (PluginHostAPI),
      // который, в свою очередь, выполняет реальный вызов.
      if ((window as any).PluginHostAPI) {
        const hostApi = (window as any).PluginHostAPI.usePluginHost(data.pluginId);
        if (hostApi && typeof hostApi[data.method] === 'function') {
          hostApi[data.method](...data.args);
        } else {
          console.error(`[Host Bridge]: Method ${data.method} not found in PluginHostAPI for ${data.pluginId}.`);
        }
      } else {
        console.error(`[Host Bridge]: PluginHostAPI not available on host. Cannot execute nativeCall.`);
      }

    } else if (data.type === 'customEvent') {
      // Плагин отправляет CustomEvent (например, requestClose)

      const event = new CustomEvent(data.name, {
        bubbles: true,
        composed: true,
        detail: data.detail
      });
      document.dispatchEvent(event);
    }
  }
};


// --- 5. Жизненный Цикл Vue ---

onMounted(initializePlugin);

onUnmounted(() => {
  // Чистим контейнер и удаляем слушатель PostMessage
  if (container.value) {
    container.value.innerHTML = '';
  }
  // Убираем слушатель, если мы в Dev Mode
  if (isDevModeUrl.value) {
    window.removeEventListener('message', handleMessageEvent);
  }
});
</script>

<template>
  <div class="h-full w-full relative">
    <div v-if="!isLoaded" class="p-4 text-center text-gray-400">
      Initializing plugin (Mode: **{{ isDevModeUrl ? 'Dev (IFrame)' : 'Prod (Custom Element)' }}**) from {{ props.pluginScriptUrl }}...
    </div>

    <div ref="container" class="h-full w-full overflow-auto">
    </div>
  </div>
</template>