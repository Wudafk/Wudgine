// composables/useContextMenu.ts
import { ref, onMounted, onUnmounted, nextTick, readonly } from 'vue';

// Определяем структуру пункта меню для TypeScript
export interface MenuItem {
    label: string;
    action?: string;
    disabled?: boolean;
    separator?: boolean;
    submenu?: MenuItem[];
    icon?: string; // Already exists, will be used for the icon
    shortcut?: string; // NEW: To display keyboard shortcuts
}

// "Безопасная зона" в пикселях
const SAFE_ZONE_PADDING = 50;

export function useContextMenu() {
    // --- Состояние (State) ---
    const isVisible = ref(false);
    const position = ref({ x: 0, y: 0 });
    const items = ref<MenuItem[]>([]);
    const contextData = ref<any>(null); // Данные, переданные при открытии (например, nodeId)
    const rootMenuElementRef = ref<HTMLElement | null>(null);

    // ... (the rest of the file remains unchanged) ...
    const isCursorInAnyMenuSafeZone = (event: MouseEvent): boolean => {
        const allMenus = document.querySelectorAll('.context-menu-instance');
        if (allMenus.length === 0) return false;

        const { clientX, clientY } = event;

        for (const menu of allMenus) {
            const rect = menu.getBoundingClientRect();
            const isInThisZone = (
                clientX >= rect.left - SAFE_ZONE_PADDING &&
                clientX <= rect.right + SAFE_ZONE_PADDING &&
                clientY >= rect.top - SAFE_ZONE_PADDING &&
                clientY <= rect.bottom + SAFE_ZONE_PADDING
            );
            if (isInThisZone) {
                return true; // Нашли совпадение, выходим
            }
        }

        return false; // Курсор вне всех безопасных зон
    };

    const handleGlobalMouseMove = (event: MouseEvent) => {
        if (isVisible.value && !isCursorInAnyMenuSafeZone(event)) {
            hide();
        }
    };

    const handleGlobalClick = (event: MouseEvent) => {
        if (isVisible.value && !isCursorInAnyMenuSafeZone(event)) {
            hide();
        }
    };

    const handleKeyDown = (event: KeyboardEvent) => {
        if (isVisible.value && event.key === 'Escape') {
            hide();
        }
    };


    const show = async (event: MouseEvent, menuItems: MenuItem[], data?: any) => {
        event.preventDefault();
        event.stopPropagation();

        items.value = menuItems;
        contextData.value = data || null;
        isVisible.value = true;

        await nextTick();

        if (rootMenuElementRef.value) {
            const menuWidth = rootMenuElementRef.value.offsetWidth;
            const menuHeight = rootMenuElementRef.value.offsetHeight;
            const screenWidth = window.innerWidth;
            const screenHeight = window.innerHeight;

            let x = event.clientX;
            let y = event.clientY;

            if (x + menuWidth > screenWidth) {
                x = screenWidth - menuWidth - 5;
            }
            if (y + menuHeight > screenHeight) {
                y = screenHeight - menuHeight - 5;
            }
            position.value = { x, y };
        }
    };

    const hide = () => {
        isVisible.value = false;
        items.value = [];
        contextData.value = null;
    };

    onMounted(() => {
        document.addEventListener('mousemove', handleGlobalMouseMove);
        document.addEventListener('mousedown', handleGlobalClick);
        document.addEventListener('keydown', handleKeyDown);

    });

    onUnmounted(() => {
        document.removeEventListener('mousemove', handleGlobalMouseMove);
        document.removeEventListener('mousedown', handleGlobalClick);
        document.removeEventListener('keydown', handleKeyDown);
    });

    return {
        isVisible: readonly(isVisible),
        position: readonly(position),
        items: readonly(items),
        contextData: readonly(contextData),
        rootMenuElementRef,
        show,
        hide,
    };
}