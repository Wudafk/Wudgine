<script setup lang="ts">
import AppHeader from "~/components/AppHeader.vue";
import EditorIndex from "~/pages/index.vue";

const items = [
  {
    label: 'Editors',
    icon: 'i-lucide-anvil',
    slot: 'editors'
  },
  {
    label: 'Projects',
    icon: 'i-lucide-pickaxe',
    slot: 'projects'
  }
]

const state = reactive({
  name: 'Benjamin Canac',
  username: 'benjamincanac',
  currentPassword: '',
  newPassword: '',
  confirmPassword: ''
})
</script>

<template>
  <div>
    <AppHeader></AppHeader>
    <EditorIndex></EditorIndex>
  </div>
</template>
