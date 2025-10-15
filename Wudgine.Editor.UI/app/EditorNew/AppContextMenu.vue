// EditorNew/AppContextMenu.vue
<template>
  <div
      v-if="localIsVisible"
      ref="menuElement"
      class="context-menu-container context-menu-instance"
      :style="{ top: `${position.y}px`, left: `${position.x}px` }"
      @contextmenu.prevent
  >
    <ul>
      <li
          v-for="(item, index) in items"
          :key="index"
          :class="{
            'menu-item': !item.separator,
            'is-disabled': item.disabled,
            'has-submenu': item.submenu,
            'menu-separator': item.separator
          }"
          @mouseenter="handleItemMouseEnter(item, $event)"
          @mouseleave="handleItemMouseLeave"
          @click.stop="handleItemClick(item)"
      >
        <template v-if="!item.separator">
          <span v-if="item.icon" class="item-icon">{{ item.icon }}</span>
          <span v-else class="item-icon-placeholder"></span>

          <span class="item-label">
            {{ parseLabel(item.label).prefix }}<u>{{ parseLabel(item.label).underlined }}</u>{{ parseLabel(item.label).suffix }}
          </span>

          <div class="spacer"></div>

          <span v-if="item.shortcut" class="item-shortcut">{{ item.shortcut }}</span>
          <span v-if="item.submenu" class="submenu-arrow">▶</span>
        </template>
      </li>
    </ul>

    <AppContextMenu
        v-if="activeSubMenu"
        :is-submenu="true"
        :items="activeSubMenu.items"
        :position="activeSubMenu.position"
        @select="bubbleSelectEvent"
    />
  </div>
</template>

<script setup lang="ts">
import { ref, computed, watch, defineExpose } from 'vue';
import { useContextMenu, type MenuItem } from '~/stores/useContextMenu';

// --- Props & Emits ---
const props = defineProps<{
  items?: MenuItem[];
  position?: { x: number; y: number };
  isSubmenu?: boolean;
}>();
const emit = defineEmits<{ (e: 'select', payload: { action: string; data: any }): void; }>();

// --- State & Logic (No changes here) ---
const menuElement = ref<HTMLElement | null>(null);
const activeSubMenu = ref<{ items: MenuItem[], position: { x: number, y: number } } | null>(null);
let hoverTimeout: number | null = null;
const {
  isVisible: globalIsVisible,
  position: globalPosition,
  items: globalItems,
  contextData,
  rootMenuElementRef,
  show,
  hide,
} = !props.isSubmenu ? useContextMenu() : { isVisible: ref(false), position: ref({x:0, y:0}), items: ref([]), contextData: ref(null), rootMenuElementRef: ref(null), show: () => {}, hide: () => {} } as any;

const localIsVisible = computed(() => props.isSubmenu || globalIsVisible.value);
const items = computed(() => props.isSubmenu ? props.items : globalItems.value);
const position = computed(() => props.isSubmenu ? props.position : globalPosition.value);

watch(menuElement, (newEl) => {
  if (!props.isSubmenu && rootMenuElementRef) {
    rootMenuElementRef.value = newEl;
  }
});

if (!props.isSubmenu) {
  watch(globalIsVisible, (newValue) => {
    if (!newValue) activeSubMenu.value = null;
  });
}

/**
 * NEW: Parses label for mnemonic underlines.
 * e.g., "Shade _Flat" -> { prefix: "Shade ", underlined: "F", suffix: "lat" }
 */
const parseLabel = (label: string = '') => {
  const anIndex = label.indexOf('_');
  if (anIndex === -1 || anIndex === label.length - 1) {
    return { prefix: label, underlined: '', suffix: '' };
  }
  return {
    prefix: label.substring(0, anIndex),
    underlined: label.substring(anIndex + 1, anIndex + 2),
    suffix: label.substring(anIndex + 2)
  };
};

// --- Event Handlers (No changes here) ---
const handleItemMouseEnter = (item: MenuItem, event: MouseEvent) => {
  if (hoverTimeout) clearTimeout(hoverTimeout);
  if (!item.submenu) {
    activeSubMenu.value = null;
    return;
  }
  const target = event.currentTarget as HTMLElement;
  const rect = target.getBoundingClientRect();
  hoverTimeout = window.setTimeout(() => {
    if (item.submenu) {
      activeSubMenu.value = {
        items: item.submenu,
        position: { x: rect.right, y: rect.top },
      };
    }
  }, 150);
};
const handleItemMouseLeave = () => {
  if(hoverTimeout) clearTimeout(hoverTimeout);
};
const handleItemClick = (item: MenuItem) => {
  if (item.disabled || item.submenu) return;
  if (item.action) {
    emit('select', { action: item.action, data: contextData.value });
  }
  if (!props.isSubmenu) hide();
};
const bubbleSelectEvent = (payload: { action: string; data: any }) => {
  emit('select', payload);
  if (!props.isSubmenu) hide();
};

defineExpose({ show });
</script>

<style scoped>
.context-menu-container {
  position: fixed;
  z-index: 1000;
  background-color: #262626; /* Darker background */
  border: 1px solid #454545;
  border-radius: 6px; /* Slightly more rounded */
  box-shadow: 0 5px 15px rgba(0, 0, 0, 0.5);
  min-width: 220px;
  padding-top: calc(5px * var(--dpr-factor));
  padding-bottom: calc(5px * var(--dpr-factor));
  padding-left: calc(6px * var(--dpr-factor));
  padding-right: calc(6px * var(--dpr-factor));
  font-size: 13px;
}

ul {
  list-style: none;
  padding: 0;
  margin: 0;
  font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, Oxygen, Ubuntu, Cantarell, 'Open Sans', 'Helvetica Neue', sans-serif;
}

.menu-item {
  color: #dcdcdc;
  /*padding: 5px 8px;*/
  height: calc(36px * var(--dpr-factor));
  border-radius: 4px;
  display: flex;
  align-items: center;
  cursor: pointer;
  user-select: none;
  /* gap: 8px;*/ /* Space between elements */
  margin-top: 2px;
  margin-bottom: 2px;
  //padding: 16px;
}

.menu-item:not(.is-disabled):hover {
  background-color: #3f6184; /* Blender's selection blue */
  color: white;
}

.menu-item.is-disabled {
  color: #7a7a7a;
  cursor: not-allowed;
}

.item-icon {
  width: 16px;
  text-align: center;
}
.item-icon-placeholder {
  width: 16px; /* Ensures alignment for items without icons */
}
.item-label {
  white-space: nowrap;
}
.item-label u {
  text-decoration: none;
  border-bottom: 1px solid #dcdcdc;
}

.spacer {
  flex-grow: 1; /* Pushes shortcut and arrow to the right */
}

.item-shortcut {
  color: #9c9c9c;
  margin-left: 16px;
}

.menu-item:not(.is-disabled):hover .item-shortcut {
  color: #e0e0e0;
}

.menu-separator {
  height: 1px;
  background-color: #454545;
  margin: 5px 0;
  padding: 0;
}

.submenu-arrow {
  font-size: 12px;
  margin-left: 8px;
}
</style>