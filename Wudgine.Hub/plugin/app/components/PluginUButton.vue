<template>
  <component
      v-if="components?.UButton"
      :is="components.UButton"
      v-bind="$attrs"
      @click="$emit('click', $event)">

    <slot />

  </component>
  <span v-else style="color: red;">[UI Error: UButton]</span>
</template>

<script setup lang="ts">
// Используем defineOptions для фиксации поведения
defineOptions({
  // Это может помочь в некоторых конфликтах наследования пропсов, но не в этом случае.
  // inheritAttrs: false
});

const props = defineProps<{
  components: {
    UButton: any | null;
  };
}>();

defineEmits(['click']);
</script>