import {defineStore} from 'pinia';
import {ref, computed, watch} from 'vue';
import {useDebounceFn} from '@vueuse/core';
import {v4 as uuidv4} from 'uuid';
import { useAppSettingsStore } from './appSettings';

// --- НАЧАЛО ИЗМЕНЕНИЙ ---

// 1. Ключ, по которому мы будем хранить данные в localStorage.
const STORAGE_KEY = 'workspace-layout-data';

// 2. Данные по умолчанию, которые будут использоваться при первом запуске.
const defaultLayouts = {
    "activeWorkspace": "Layout",
    "workspaces": {
        "Layout": {
            "id": "root_layout",
            "type": "leaf",
            "editorType": "3D Viewport"
        },
        "Modeling": {
            "id": "root_modeling",
            "type": "container",
            "splitDirection": "horizontal",
            "splitPercentage": 75,
            "children": [
                {
                    "id": "model_view",
                    "type": "leaf",
                    "editorType": "3D Viewport"
                },
                {
                    "id": "model_props",
                    "type": "container",
                    "splitDirection": "vertical",
                    "splitPercentage": 50,
                    "children": [
                        {
                            "id": "model_outliner",
                            "type": "leaf",
                            "editorType": "Outliner"
                        },
                        {
                            "id": "model_details",
                            "type": "leaf",
                            "editorType": "Properties"
                        }
                    ]
                }
            ]
        },
        "Shading": {
            "id": "root_shading",
            "type": "leaf",
            "editorType": "Shader Editor"
        }
    }
};

// --- КОНЕЦ ИЗМЕНЕНИЙ ---

export const useWorkspaceLayoutStore = defineStore('workspaceLayout', () => {
    // --- STATE ---
    const workspaces = ref({});
    const activeWorkspaceName = ref(null);
    const isLoading = ref(true);

    // --- GETTERS ---
    const activeLayout = computed(() => {
        if (activeWorkspaceName.value && workspaces.value[activeWorkspaceName.value]) {
            return workspaces.value[activeWorkspaceName.value];
        }
        return null;
    });

    const workspaceNames = computed(() => workspaces.value ? Object.keys(workspaces.value) : []);

    // --- PRIVATE HELPERS ---

    /**
     * Рекурсивно ищет узел по ID.
     */
    const findNodeById = (node, id) => {
        if (!node) return null;
        if (node.id === id) return {node};
        if (node.type === 'container' || node.type === 'quad-container') {
            for (const child of node.children) {
                const result = findNodeById(child, id);
                if (result) return {...result, parent: node};
            }
        }
        return null;
    };

    /**
     * Рекурсивно считает количество конечных узлов ('leaf') в поддереве.
     */
    const _countLeafNodes = (node) => {
        if (!node) return 0;
        if (node.type === 'leaf') {
            return 1;
        }
        if (node.type === 'container' && node.children) {
            return node.children.reduce((sum, child) => sum + _countLeafNodes(child), 0);
        }
        return 0;
    };


    /**
     * Рекурсивно нормализует макет (Clamping & Pushing).
     * @returns {requiredWidth, requiredHeight} - минимальный размер, требуемый данному узлу.
     */
// workspaceLayout.ts
// Path: stores/workspaceLayout.ts

// ... (rest of the file is unchanged)

    const _calculateMins = (isHorizontal, child1Reqs, child2Reqs) => {
        let minSize1, minSize2, minContainerSize, orthogonalMaxSize;
        if (isHorizontal) {
            minSize1 = child1Reqs.minWidth;
            minSize2 = child2Reqs.minWidth;
            minContainerSize = minSize1 + minSize2 + DIVIDER_SIZE_PX;
            orthogonalMaxSize = Math.max(child1Reqs.minHeight, child2Reqs.minHeight);
        } else { // vertical
            minSize1 = child1Reqs.minHeight;
            minSize2 = child2Reqs.minHeight;
            minContainerSize = minSize1 + minSize2 + DIVIDER_SIZE_PX;
            orthogonalMaxSize = Math.max(child1Reqs.minWidth, child2Reqs.minWidth);
        }
        return { minSize1, minSize2, minContainerSize, orthogonalMaxSize };
    };

    /**
     * Рекурсивно нормализует макет (Clamping & Pushing).
     * @param {object} node - Текущий узел для нормализации.
     * @param {number} totalWidthPx - Доступная ширина для этого узла.
     * @param {number} totalHeightPx - Доступная высота для этого узла.
     * @param {number} push - "Сила сжатия" в пикселях, которую нужно попытаться поглотить.
     * @returns {{minWidth: number, minHeight: number}} - Минимальный размер, требуемый узлу.
     */

    /**
     * Рекурсивно нормализует макет, обеспечивая соблюдение минимальных размеров (64px)
     * и передавая "push" (недостаток места) вниз по дереву для Flexbox-контейнеров.
     *
     * @param {LayoutNode} node Текущий узел макета.
     * @param {number} totalWidthPx Общая ширина, доступная для этого узла (передается сверху).
     * @param {number} totalHeightPx Общая высота, доступная для этого узла (передается сверху).
     * @param {number} push Дополнительное "сжатие" в пикселях, требуемое от родителя (только для Flexbox).
     * @returns {{minWidth: number, minHeight: number}} Минимальные размеры, требуемые этим узлом.
     */
    function _normalizeLayout(node, totalWidthPx, totalHeightPx, push = 0) {

        const appSettingsStore = useAppSettingsStore();
        const MIN_AREA_SIZE_PX = appSettingsStore.minAreaSizePx; // Значение minAreaSizePx как Ref

        // --- КОНСТАНТЫ ---
        const DIVIDER_SIZE_PX = appSettingsStore.splitterThicknessPx;
        const PIXEL_TOLERANCE_PX = 0.5;

        // 1. Базовый случай: Лист (конечное окно)
        if (node.type === 'leaf') {
            return { minWidth: MIN_AREA_SIZE_PX, minHeight: MIN_AREA_SIZE_PX };
        }

        // 2. QUAD-КОНТЕЙНЕР (2x2 Grid)
        if (node.type === 'quad-container') {

            // --- ПРОХОД "СНИЗУ-ВВЕРХ" (Сбор минимальных требований) ---
            // Индексы: 0:UL, 1:UR, 2:LL, 3:LR
            const childMins = node.children.map((child, index) => {
                const mins = _normalizeLayout(child, 0, 0, 0);
                return mins;
            });

            // Рассчитываем минимальную общую ШИРИНУ
            const minWidthLeft = Math.max(childMins[0].minWidth, childMins[2].minWidth);
            const minWidthRight = Math.max(childMins[1].minWidth, childMins[3].minWidth);
            const minWidth = minWidthLeft + minWidthRight + DIVIDER_SIZE_PX;

            // Рассчитываем минимальную общую ВЫСОТУ
            const minHeightTop = Math.max(childMins[0].minHeight, childMins[1].minHeight);
            const minHeightBottom = Math.max(childMins[2].minHeight, childMins[3].minHeight);
            const minHeight = minHeightTop + minHeightBottom + DIVIDER_SIZE_PX;

            // --- ПРОХОД "СВЕРХУ-ВНИЗ" (Клэмпинг процентов) ---
            if (totalWidthPx > 0 && totalHeightPx > 0) {

                let finalWidth1 = 0;
                let finalWidth2 = 0;
                let finalHeight1 = 0;
                let finalHeight2 = 0;

                // A. Нормализация X-разделителя (Вертикальный, делит на Left/Right)
                if (totalWidthPx >= minWidth) { // Проверяем, что контейнер достаточно широк

                    const rawPercentageX = node.percentageX;

                    // --- ИСПРАВЛЕННЫЙ РАСЧЕТ ГРАНИЦ ОТНОСИТЕЛЬНО totalWidthPx ---

                    // 1. Минимальный процент для ЛЕВОГО столбца (Area 1)
                    const minPercentageX = (minWidthLeft / totalWidthPx) * 100;

                    // 2. Максимальный процент для ЛЕВОГО столбца (Area 1), чтобы ПРАВЫЙ столбец (Area 2) был не менее minWidthRight
                    const maxMovementPx = totalWidthPx - DIVIDER_SIZE_PX - minWidthRight;
                    const maxPercentageX = (maxMovementPx / totalWidthPx) * 100;

                    // Клэмпинг процента
                    const clampedPercentageX = Math.max(minPercentageX, Math.min(maxPercentageX, rawPercentageX));
                    node.percentageX = Math.round(clampedPercentageX * 1000000) / 1000000; // Округляем до 6 знаков

                    // Рассчитываем окончательные размеры в пикселях после клэмпинга
                    finalWidth1 = (node.percentageX / 100) * totalWidthPx;
                    finalWidth2 = totalWidthPx - finalWidth1 - DIVIDER_SIZE_PX;

                    // Принудительное исправление (Nuclear Option) для компенсации ошибки округления
                    // Если W2 *очень* близко к minWidthRight, но чуть больше (например, 65.0001px), принудительно устанавливаем 64px.
                    if (Math.abs(finalWidth2 - minWidthRight) < PIXEL_TOLERANCE_PX && finalWidth2 > minWidthRight) {
                        const targetW1 = totalWidthPx - DIVIDER_SIZE_PX - minWidthRight;
                        node.percentageX = (targetW1 / totalWidthPx) * 100;
                        finalWidth1 = targetW1;
                        finalWidth2 = minWidthRight;
                        console.warn(`[NORMALIZE:${node.id}:QUAD:X] !!! FORCED FIX APPLIED !!! New pX: ${node.percentageX.toFixed(6)}%. New W2: ${finalWidth2.toFixed(4)}px`);
                    }

                } else {
                    // Контейнер слишком мал, устанавливаем проценты на минимум и используем minWidth
                    node.percentageX = (minWidthLeft / totalWidthPx) * 100;
                    finalWidth1 = minWidthLeft;
                    finalWidth2 = minWidthRight;
                    console.warn(`[NORMALIZE:${node.id}:QUAD:X] Container too small (${totalWidthPx}px). Forcing W: W1=${finalWidth1}px, W2=${finalWidth2}px`);
                }


                // B. Нормализация Y-разделителя (Горизонтальный, делит на Top/Bottom)
                if (totalHeightPx >= minHeight) {
                    const rawPercentageY = node.percentageY;

                    // 1. Минимальный процент для ВЕРХНЕЙ строки (Area 1)
                    const minPercentageY = (minHeightTop / totalHeightPx) * 100;

                    // 2. Максимальный процент для ВЕРХНЕЙ строки (Area 1)
                    const maxMovementPxY = totalHeightPx - DIVIDER_SIZE_PX - minHeightBottom;
                    const maxPercentageY = (maxMovementPxY / totalHeightPx) * 100;

                    // Клэмпинг процента
                    const clampedPercentageY = Math.max(minPercentageY, Math.min(maxPercentageY, rawPercentageY));
                    node.percentageY = Math.round(clampedPercentageY * 1000000) / 1000000;

                    // Рассчитываем окончательные размеры в пикселях
                    finalHeight1 = (node.percentageY / 100) * totalHeightPx;
                    finalHeight2 = totalHeightPx - finalHeight1 - DIVIDER_SIZE_PX;
                } else {
                    // Контейнер слишком мал
                    node.percentageY = (minHeightTop / totalHeightPx) * 100;
                    finalHeight1 = minHeightTop;
                    finalHeight2 = minHeightBottom;
                    console.warn(`[NORMALIZE:${node.id}:QUAD:Y] Container too small (${totalHeightPx}px). Forcing H: H1=${finalHeight1}px, H2=${finalHeight2}px`);
                }


                // C. Рекурсивный вызов для детей с окончательными, нормализованными размерами (Сверху-Вниз)
                // UL (0): W=finalWidth1, H=finalHeight1
                _normalizeLayout(node.children[0], finalWidth1, finalHeight1, 0);
                // UR (1): W=finalWidth2, H=finalHeight1
                _normalizeLayout(node.children[1], finalWidth2, finalHeight1, 0);
                // LL (2): W=finalWidth1, H=finalHeight2
                _normalizeLayout(node.children[2], finalWidth1, finalHeight2, 0);
                // LR (3): W=finalWidth2, H=finalHeight2
                _normalizeLayout(node.children[3], finalWidth2, finalHeight2, 0);
            }

            // 3. Возвращаем минимальные размеры, требуемые этим узлом
            return { minWidth, minHeight };
        }

        // 3. ОБЫЧНЫЙ КОНТЕЙНЕР (Flexbox) - Добавлено логирование
        if (node.type !== 'container' || !node.children || node.children.length !== 2) {
            return { minWidth: 0, minHeight: 0 };
        }

        const child1 = node.children[0];
        const child2 = node.children[1];
        const isHorizontal = node.splitDirection === 'horizontal';

        // 4. ПРОХОД "СНИЗУ-ВВЕРХ" (Сбор информации)
        const child1MinReqs = _normalizeLayout(child1, 0, 0, 0);
        const child2MinReqs = _normalizeLayout(child2, 0, 0, 0);

        // Временно, для логирования, восстановим расчет minSize1/2 (требуется _calculateMins в реальном коде)
        const minSize1 = isHorizontal ? child1MinReqs.minWidth : child1MinReqs.minHeight;
        const minSize2 = isHorizontal ? child2MinReqs.minWidth : child2MinReqs.minHeight;
        const minContainerSize = minSize1 + minSize2 + DIVIDER_SIZE_PX;
        const orthogonalMaxSize = isHorizontal ? Math.max(child1MinReqs.minHeight, child2MinReqs.minHeight) : Math.max(child1MinReqs.minWidth, child2MinReqs.minWidth);

        // 5. ПРИМЕНЕНИЕ ЛОГИКИ (Основной проход)
        const availableSizePx = isHorizontal ? totalWidthPx : totalHeightPx;
        const availableForChildren = availableSizePx - DIVIDER_SIZE_PX;
        const isPrimaryDimension = totalWidthPx > 0 && totalHeightPx > 0;

        if (isPrimaryDimension && availableForChildren > 0) {
            // Сначала пытаемся поглотить "push" от родителя, регулируя свой процент
            if (push > 0) {
                const currentSize1 = availableForChildren * (node.splitPercentage / 100);
                const spaceToShrink1 = currentSize1 - minSize1;

                if (spaceToShrink1 > 0) {
                    const canShrinkBy = Math.min(spaceToShrink1, push);
                    const newSize1 = currentSize1 - canShrinkBy;

                    node.splitPercentage = (newSize1 / availableForChildren) * 100;
                }
            }

            // Логика "зажимания"
            const desiredSplitPoint = availableForChildren * (node.splitPercentage / 100);
            const minSplitPoint = minSize1;
            const maxSplitPoint = availableForChildren - minSize2;

            // --- ДОБАВЬТЕ ЭТОТ БЛОК ЛОГИРОВАНИЯ ---
            console.log(`[Normalize] ID: ${node.id}`, {
                direction: node.splitDirection,
                initialPct: node.splitPercentage,
                availablePx: availableForChildren,
                desiredPx: desiredSplitPoint,
                minPx: minSplitPoint,
                maxPx: maxSplitPoint,
            });
            // --- КОНЕЦ БЛОКА ЛОГИРОВАНИЯ ---

            const finalSplitPoint = Math.max(minSplitPoint, Math.min(desiredSplitPoint, maxSplitPoint));

            node.splitPercentage = (finalSplitPoint / availableForChildren) * 100;

            // 6. ПРОХОД "СВЕРХУ-ВНИЗ" (Распределение и передача "push")
            const finalSize1Px = availableForChildren * (node.splitPercentage / 100);
            const finalSize2Px = availableForChildren - finalSize1Px;

            // Вычисляем новый "push" для дочерних элементов
            const pushForChild1 = Math.max(0, minSize1 - finalSize1Px);
            const pushForChild2 = Math.max(0, minSize2 - finalSize2Px);

            _normalizeLayout(
                child1,
                isHorizontal ? finalSize1Px : totalWidthPx,
                isHorizontal ? totalHeightPx : finalSize1Px,
                pushForChild1
            );
            _normalizeLayout(
                child2,
                isHorizontal ? finalSize2Px : totalWidthPx,
                isHorizontal ? totalHeightPx : finalSize2Px,
                pushForChild2
            );
        }

        // 7. ВОЗВРАТ РЕЗУЛЬТАТОВ
        return isHorizontal
            ? { minWidth: minContainerSize, minHeight: orthogonalMaxSize }
            : { minWidth: orthogonalMaxSize, minHeight: minContainerSize };
    }

    /**
     * Загружает макеты из localStorage.
     */
    function loadLayouts() {
        isLoading.value = true;
        try {
            const savedData = localStorage.getItem(STORAGE_KEY);
            if (savedData) {
                const parsedData = JSON.parse(savedData);
                workspaces.value = parsedData.workspaces;
                activeWorkspaceName.value = parsedData.activeWorkspace;
            } else {
                workspaces.value = defaultLayouts.workspaces;
                activeWorkspaceName.value = defaultLayouts.activeWorkspace;
            }
        } catch (error) {
            console.error('Failed to load layouts from localStorage:', error);
            workspaces.value = defaultLayouts.workspaces;
            activeWorkspaceName.value = defaultLayouts.activeWorkspace;
        } finally {
            isLoading.value = false;
        }
    }

    /**
     * Сохраняет все рабочие пространства в localStorage с задержкой.
     */
    const saveLayouts = useDebounceFn(() => {
        if (!activeWorkspaceName.value || !workspaces.value) return;
        try {
            const stateToSave = {
                activeWorkspace: activeWorkspaceName.value,
                workspaces: workspaces.value,
            };
            localStorage.setItem(STORAGE_KEY, JSON.stringify(stateToSave));
            console.log('Layouts saved to localStorage.');
        } catch (error) {
            console.error('Failed to save layouts to localStorage:', error);
        }
    }, 1000);

    /**
     * Устанавливает активное рабочее пространство.
     */
    function setActiveWorkspace(name) {
        if (workspaces.value[name]) {
            activeWorkspaceName.value = name;
        }
    }

    /**
     * Добавляет новое рабочее пространство.
     */
    function addWorkspace() {
        let newName = 'New Workspace';
        let counter = 1;
        while (workspaces.value[newName]) {
            newName = `New Workspace.${counter++}`;
        }

        workspaces.value[newName] = {
            id: uuidv4(),
            type: 'leaf',
            editorType: '3D Viewport'
        };

        setActiveWorkspace(newName);
    }


    /**
     * Делит узел на четыре части.
     */
    function quadSplitNode(nodeId, percentageX, percentageY, rootRect) { // <-- ИЗМЕНЕНО
        const layout = activeLayout.value;
        if (!layout) return;
        const searchResult = findNodeById(layout, nodeId);
        if (!searchResult || searchResult.node.type !== 'leaf') return;

        const {node} = searchResult;
        const oldNode = {...node};

        node.type = 'quad-container';
        node.percentageX = percentageX;
        node.percentageY = percentageY;
        delete node.editorType;

        node.children = [
            {...oldNode, id: uuidv4(), editorType: oldNode.editorType},
            {id: uuidv4(), type: 'leaf', editorType: 'Outliner'},
            {id: uuidv4(), type: 'leaf', editorType: 'Properties'},
            {id: uuidv4(), type: 'leaf', editorType: 'Timeline'}
        ];

        // ✅ КЛЮЧЕВОЕ ИСПРАВЛЕНИЕ:
        // Аналогично, вызываем нормализацию сразу же.
        if (rootRect && rootRect.width > 0 && rootRect.height > 0) {
            _normalizeLayout(activeLayout.value, rootRect.width, rootRect.height);
        }
    }


    /**
     * Делит текущий узел.
     */
    function splitNode(nodeId, direction, percentage, rootRect) { // <-- ИЗМЕНЕНО
        console.log(`[splitNode] ПОЛУЧЕНО: direction="${direction}", percentage=${percentage}`);

        const layout = activeLayout.value;
        if (!layout) return;
        const result = findNodeById(layout, nodeId);

        if (result && result.node.type === 'leaf') {
            const oldNode = result.node;

            const newContainer = {
                id: uuidv4(),
                type: 'container',
                splitDirection: direction,
                splitPercentage: percentage,
                children: [
                    { ...oldNode, id: uuidv4() },
                    { id: uuidv4(), type: 'leaf', editorType: '3D Viewport' }
                ],
            };
            Object.assign(oldNode, newContainer);

            // ✅ КЛЮЧЕВОЕ ИСПРАВЛЕНИЕ:
            // Вызываем нормализацию сразу после изменения структуры.
            // Это гарантирует, что Vue получит уже корректно рассчитанный макет.
            if (rootRect && rootRect.width > 0 && rootRect.height > 0) {
                _normalizeLayout(activeLayout.value, rootRect.width, rootRect.height);
            }
        }
    }

    function normalizeLayout(rootRect) {
        if (activeLayout.value && rootRect && rootRect.width > 0 && rootRect.height > 0) {
            _normalizeLayout(activeLayout.value, rootRect.width, rootRect.height);
        }
    }

    /**
     * Объединяет дочерние узлы в один.
     */
    function joinNodes(parentId, childToKeepId) {
        let layout = activeLayout.value;
        if (!layout) return;
        const searchResult = findNodeById(layout, parentId);
        if (!searchResult || searchResult.node.type !== 'container') return;

        const {node: container, parent} = searchResult;
        const childToKeep = container.children.find(c => c.id === childToKeepId);

        if (!parent) {
            workspaces.value[activeWorkspaceName.value] = {...childToKeep};
        } else {
            const containerIndex = parent.children.findIndex(c => c.id === parentId);
            parent.children[containerIndex] = childToKeep;
        }
    }

    /**
     * Обновляет процент разделения и запускает глобальную нормализацию макета.
     */
    function updateSplitPercentage(containerId, newPercentage, parentRect, rootRect) {
        const layout = activeLayout.value;
        if (!layout) return;
        const result = findNodeById(layout, containerId);

        if (result && result.node.type === 'container') {
            const node = result.node;
            node.splitPercentage = Math.max(0, Math.min(100, newPercentage));

            // --- СИНХРОНИЗАЦИЯ QUAD-SPLIT ---

            // // A. Если мы двигаем ГОРИЗОНТАЛЬНЫЙ разделитель (child.splitDirection == 'horizontal'),
            // // и он является частью Quad-Split (node.isQuad), синхронизируем его с соседом (sibling).
            // if (node.isQuad && node.splitDirection === 'horizontal' && result.parent) {
            //     // Ищем брата (sibling) по вертикальному контейнеру
            //     const sibling = result.parent.children.find(c => c.id !== containerId);
            //
            //     if (sibling && sibling.isQuad && sibling.splitDirection === 'horizontal') {
            //         // Синхронизируем процент разделения с его "братом"
            //         sibling.splitPercentage = node.splitPercentage;
            //     }
            // }

            // B. Если мы двигаем ВЕРТИКАЛЬНЫЙ разделитель (node.splitDirection == 'vertical'),
            // который является корневым для Quad-Split, НИЧЕГО ДОПОЛНИТЕЛЬНО НЕ ДЕЛАЕМ,
            // так как он уже меняет размер своих детей.
            // Нам нужно, чтобы горизонтальные разделители сохраняли X%.

            // --- КОНЕЦ СИНХРОНИЗАЦИИ QUAD-SPLIT ---

            // Вызываем нормализацию для пересчета размеров и сохранения изменений.
            _normalizeLayout(activeLayout.value, rootRect.width, rootRect.height);
        }
    }

    /**
     * Изменяет тип редактора конечного узла.
     */
    function changeEditorType(nodeId, newEditorType) {
        const layout = activeLayout.value;
        if (!layout) return;
        const result = findNodeById(layout, nodeId);
        if (result && result.node.type === 'leaf') {
            result.node.editorType = newEditorType;
        }
    }

    /**
     * Обновляет процент разделения для quad-контейнера, учитывая минимальный размер области.
     * @param containerId ID quad-контейнера.
     * @param direction 'x' (вертикальный разделитель) или 'y' (горизонтальный разделитель).
     * @param rawPercentage Новый "сырой" процент, полученный от мыши.
     * @param containerWidth Ширина текущего quad-контейнера (в px).
     * @param containerHeight Высота текущего quad-контейнера (в px).
     */
    function updateQuadSplitPercentage(containerId, direction, rawPercentage, containerWidth, containerHeight, rootRect) {
        const layout = activeLayout.value;
        if (!layout) return;
        const result = findNodeById(layout, containerId);

        if (result && result.node.type === 'quad-container') {
            const node = result.node;

            // 1. Применяем СЫРОЙ процент (клэмпинг 0-100)
            if (direction === 'x') {
                node.percentageX = Math.max(1, Math.min(99, rawPercentage));
            } else if (direction === 'y') {
                node.percentageY = Math.max(1, Math.min(99, rawPercentage));
            }

            // 2. Вызываем глобальную нормализацию (clamping based on 64px min)
            // Вся логика минимального размера теперь лежит в _normalizeLayout
            if (rootRect && rootRect.width > 0 && rootRect.height > 0) {
                _normalizeLayout(activeLayout.value, rootRect.width, rootRect.height);
            }
        }
    }

    /**
     * Обновляет центральную точку разделения для quad-контейнера.
     */
    function updateQuadSplitCenter(containerId, newPercentageX, newPercentageY, rootRect) {
        const layout = activeLayout.value;
        if (!layout) return;
        const result = findNodeById(layout, containerId);

        if (result && result.node.type === 'quad-container') {
            const node = result.node;

            // 1. Применяем "сырые" проценты
            node.percentageX = newPercentageX;
            node.percentageY = newPercentageY;

            // 2. Вызываем глобальную нормализацию, которая сделает всю сложную работу
            // по "зажиманию" (clamping) значений в допустимых границах (64px)
            if (rootRect && rootRect.width > 0 && rootRect.height > 0) {
                _normalizeLayout(activeLayout.value, rootRect.width, rootRect.height);
            }
        }
    }

    // Автоматическое сохранение при любых изменениях
    watch([workspaces, activeWorkspaceName], () => {
        saveLayouts();
    }, {deep: true});

    return {
        workspaces,
        activeWorkspaceName,
        isLoading,
        activeLayout,
        workspaceNames,
        loadLayouts,
        setActiveWorkspace,
        addWorkspace,
        splitNode,
        normalizeLayout,
        joinNodes,
        updateSplitPercentage, // <-- ОБНОВЛЕННЫЙ ЭКСПОРТ
        updateQuadSplitPercentage,
        updateQuadSplitCenter,
        changeEditorType,
        findNodeById,
        quadSplitNode,
        _normalizeLayout, // Экспорт для отладки
    };
});