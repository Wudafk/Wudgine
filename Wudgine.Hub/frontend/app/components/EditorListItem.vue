<script setup>
import { defineEmits } from 'vue'; // В Nuxt/Vue 3 это не всегда обязательно, но добавляет ясности

/**
 * Объявляем события (emits), которые компонент может генерировать.
 * Это критически важный шаг. Мы объявим события для каждого действия.
 */
const emit = defineEmits(['setDefault', 'downloadAndInstall', 'deleteEditor']);

/**
 * Этот компонент принимает один пропс 'item'.
 * Ожидается, что 'item' имеет свойства, такие как 'id' и 'name' (или 'version').
 */
const props = defineProps({
  item: {
    type: Object, // Ожидаем объект, например: { id: 1, name: 'v1.0.0', path: '/editors/v1.0.0' }
    required: true,
    // Вы можете добавить более строгий валидатор:
    validator: (value) => {
      return typeof value.id === 'number' || typeof value.id === 'string';
    },
  },
});

// Если вам нужно использовать реактивное состояние, вы можете его объявить здесь.

/**
 * Функция для обработки клика, например, выбора редактора.
 */
// const selectEditor = () => {
//   console.log(`Выбран редактор: ${props.item.name || props.item.id}`);
//   // Здесь можно использовать эмиты для связи с родительским компонентом
//   // emit('editorSelected', props.item.id);
// };

const setDefault = () => {
  // Останавливаем всплытие, чтобы не сработал клик по div (selectEditor)
  console.log(`Установить по умолчанию: ${props.item.id}`);
  emit('setDefault', props.item.id);
};

const downloadAndInstall = () => {
  // Останавливаем всплытие
  console.log(`Загрузка/Установка: ${props.item.id}`);
  emit('downloadAndInstall', props.item.id);
};

// const progressValue = computed(() => {return props.progress;})
const progressValue = computed(() => {return props.item.progressValue;})

const deleteEditor = () => {
  // Эмитируем событие, которое родительский компонент будет обрабатывать
  console.log(`Запрос на удаление редактора: ${props.item.id}`);
  emit('deleteEditor', props.item.id);
};

// --- НОВЫЙ РЕАКТИВНЫЙ ОБЪЕКТ МЕНЮ ---
const dropdownItems = computed(() => {
  // Доступ к props.item внутри computed гарантирует реактивность
  const isDisabled = props.item.isDefault;

  return [
    [{
      label: 'Удалить версию',
      icon: 'i-lucide-trash-2',
      onSelect() {
        // Мы вызываем обертку-функцию, чтобы избежать ошибок с контекстом
        deleteEditor();
      },
      class: 'text-red-500 hover:bg-red-50',

      // !!! КРИТИЧЕСКОЕ ИЗМЕНЕНИЕ: Использование реактивной переменной !!!
      disabled: isDisabled,
      tooltip: isDisabled
          ? 'Сначала выберите другой редактор по умолчанию'
          : 'Удалить эту версию редактора'
    }]
  ];
});

</script>

<template>
  <div
      class="editor-list-item"
      @click="selectEditor"
      role="button"
      tabindex="0"
      :aria-labelledby="`editor-name-${item.id}`"
  >
    props.item.isDefault: {{item.isDefault}}
    <div class="item-icon">
      <UIcon name="i-lucide-anvil" size="24" />

<!--      <svg viewBox="0 0 24 24" fill="currentColor" width="24" height="24">-->
<!--        <path d="M10 20v-6h4v6h5v-8h3L12 3 2 12h3v8z"/>-->
<!--      </svg>-->
    </div>

    <div class="item-details">
      <span class="item-name" :id="`editor-name-${item.id}`">
        {{ item.name || `Editor v.${item.id}` }}
      </span>

      <small class="item-path">
        Путь: {{ item.path || 'Не указан' }}
      </small>
    </div>

    <div class="item-action" v-if="item.isInstalled">
      <UButton v-if="!item.isDefault" color="neutral" variant="outline" @click.stop="setDefault">Set as default</UButton>
      <UButton v-else
               icon="i-lucide-check"
               color="primary"
               variant="outline"
               :ui="{
      leadingIcon: 'text-primary'
    }"
      >
        Is Default
      </UButton>
    </div>

    <div class="item-action" v-if="!item.isInstalled">
      <div v-if="item.isDownloading" class="download-progress-container">
<!--        item.progressValue: {{progressValue }}-->

        <UProgress v-model="progressValue" :max="100" class="relative">
        </UProgress>
        <span class="progress-text">{{ Math.round(progressValue) }}% Downloading...</span>

<!--        <UProgress :value="progressValue" :max="100" class="progress-bar" />-->
      </div>
<!--      <UButton v-if="item.isDownloading" color="primary" variant="outline" @click.stop="downloadAndInstall">-->
<!--        <div>-->
<!--          Downloading...-->
<!--        </div>-->
<!--      </UButton>-->
      <UButton v-else-if="!item.isInstalled" color="neutral" variant="outline" @click.stop="downloadAndInstall">Download and install</UButton>
      <UButton v-else
               icon="i-lucide-check"
               color="primary"
               variant="outline"
               :ui="{
      leadingIcon: 'text-primary'
    }"
      >
        Installed
      </UButton>
    </div>

      <UDropdownMenu v-if="item.isInstalled && !item.isDefault" :items="dropdownItems" :popper="{ placement: 'bottom-end' }">
        <UButton color="gray" variant="ghost" icon="i-lucide-more-vertical" />
      </UDropdownMenu>
  </div>
</template>

<style scoped>
/* 🎨 Стилизация компонента */
.editor-list-item {
  display: flex;
  align-items: center;
  padding: 12px 16px;
  margin-bottom: 8px;
  background-color: #ffffff; /* Светлый фон */
  border: 1px solid #e0e0e0;
  border-radius: 8px;
  cursor: pointer;
  transition: background-color 0.2s, box-shadow 0.2s;
}

.editor-list-item:hover {
  background-color: #f5f5f5; /* Легкое выделение при наведении */
  box-shadow: 0 2px 4px rgba(0, 0, 0, 0.05);
}

.item-icon {
  flex-shrink: 0;
  margin-right: 16px;
  color: #3b82f6; /* Синий цвет для иконки */
}
.item-icon {
  /* Фиксируем размеры, чтобы зарезервировать пространство */
  width: 24px;
  height: 24px;

  flex-shrink: 0;
  margin-right: 16px;
  color: #3b82f6;
}

.item-details {
  flex-grow: 1;
  display: flex;
  flex-direction: column;
}

.item-name {
  font-weight: 600;
  color: #1f2937;
}

.item-path {
  font-size: 0.85em;
  color: #6b7280;
}

.item-action {
  flex-shrink: 0;
  margin-left: 20px;
}

.select-button {
  padding: 6px 12px;
  background-color: #3b82f6;
  color: white;
  border: none;
  border-radius: 6px;
  cursor: pointer;
  transition: background-color 0.2s;
}

.select-button:hover {
  background-color: #2563eb;
}

.selected-button {
  padding: 6px 12px;
  background-color: grey;
  color: white;
  border: none;
  border-radius: 6px;
  cursor: pointer;
  transition: background-color 0.2s;
}

/* Контейнеры действий должны иметь фиксированную ширину для выравнивания */
.item-action {
  flex-shrink: 0;
  margin-left: 20px;
}

.action-default {
  width: 110px; /* Фиксированная ширина для кнопки "Set as default" */
  text-align: right;
}

.action-dropdown {
  width: 32px; /* Ширина для кнопки-иконки */
  margin-left: 10px;
}
</style>