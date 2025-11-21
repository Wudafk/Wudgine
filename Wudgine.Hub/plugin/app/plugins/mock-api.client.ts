// plugins/mock-api.client.ts
// Этот плагин будет работать только на клиенте и в режиме разработки

export default defineNuxtPlugin(nuxtApp => {
    // @ts-ignore
    if (process.dev && !window.editorAPI) {
        console.log("🔌 MOCK API LOADED");
        // @ts-ignore
        window.editorAPI = {
            selectObject(id: string) {
                console.log(`[Mock API] Selected object: ${id}`);
                // Можно даже эмитировать ответ
                return Promise.resolve({ id, name: `Mock Object ${id}` });
            },
            getSceneState() {
                console.log("[Mock API] Getting scene state");
                return Promise.resolve({
                    objects: [
                        { id: 'obj-1', name: 'Cube' },
                        { id: 'obj-2', name: 'Sphere' },
                    ],
                    cameraPosition: { x: 0, y: 0, z: 5 }
                });
            }
        };
    }
});