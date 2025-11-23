// Тип для отдельного окна-листа
interface WindowNode {
    type: 'WINDOW';
    id: string; // ID окна или плагина
    // ... другие свойства окна (например, title)
}

// Тип для контейнера-разделителя (внутренней ноды)
interface SplitContainer {
    type: 'SPLIT';
    direction: 'vertical' | 'horizontal'; // Как делятся дочерние элементы
    ratio: number; // Соотношение разделения первого дочернего элемента (например, 0.3 для 30%)

    // Дочерние элементы - могут быть как окнами, так и другими контейнерами!
    children: [LayoutNode, LayoutNode];
}

// Общий тип для любой ноды в дереве
type LayoutNode = WindowNode | SplitContainer;

// --- Пример начального состояния ---
export const initialLayout: LayoutNode = {
    type: 'SPLIT',
    direction: 'horizontal',
    ratio: 0.5,
    children: [
        { type: 'WINDOW', id: 'PanelA' },
        {
            type: 'SPLIT',
            direction: 'vertical',
            ratio: 0.7,
            children: [
                { type: 'WINDOW', id: 'PanelB' },
                { type: 'WINDOW', id: 'PanelC' },
            ]
        },
    ],
};