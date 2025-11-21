// plugins/editor-api.client.ts
// Это реальное API, которое будет использовать плагин

// Импортируем типы из общего пакета или просто дублируем для примера
interface SceneObject {
    id: string;
    name: string;
}

interface EditorAPI {
    getSceneState: () => Promise<{ objects: SceneObject[] }>;
    selectObject: (id: string) => Promise<SceneObject>;
}

export default defineNuxtPlugin(nuxtApp => {
    const editorAPI: EditorAPI = {
        async selectObject(id: string) {
            console.log(`[Host API] Plugin selected object: ${id}`);
            // Здесь будет реальная логика движка
            const obj = { id, name: `Real Object ${id}` };
            // Хост может уведомить другие части своего UI
            // useEventBus().emit('objectSelected', obj);
            return obj;
        },
        async getSceneState() {
            console.log("[Host API] Plugin requested scene state");
            // Реальная логика получения данных от движка
            return {
                objects: [
                    { id: 'real-obj-1', name: 'Player' },
                    { id: 'real-obj-2', name: 'Enemy' },
                    { id: 'real-obj-3', name: 'Camera' },
                ],
            };
        }
    };

    // Предоставляем API глобально
    (window as any).editorAPI = editorAPI;
});