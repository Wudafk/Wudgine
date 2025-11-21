<template>
  <div class="workspace-tabs">
    <div
        v-for="name in store.workspaceNames"
        :key="name"
        :class="['tab', { active: name === store.activeWorkspaceName }]"
        @click="store.setActiveWorkspace(name)"
    >
      {{ name }}
    </div>
    <div class="tab add-tab" @click="store.addWorkspace()">+</div>
  </div>
</template>

<script setup>
import { useWorkspaceLayoutStore } from '~/stores/workspaceLayout';
const store = useWorkspaceLayoutStore();
</script>

<style scoped>
.workspace-tabs {
  display: flex;
  background-color: #2b2b2b;
  flex-shrink: 0;
  user-select: none;
}
.tab {
  padding: 8px 16px;
  cursor: pointer;
  color: #aaa;
  border-right: 1px solid #333;
}
.tab:hover {
  background-color: #444;
  color: #fff;
}
.tab.active {
  background-color: #333; /* Цвет фона основного рабочего пространства */
  color: #fff;
  border-bottom: 2px solid #55aaff;
}
.add-tab {
  font-weight: bold;
}
</style>