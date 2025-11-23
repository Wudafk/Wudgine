// global.d.ts
// Объявляем, что Window будет иметь новое свойство `myApp`

import type {EntityQueryFilter} from "Wudgine/ECS/EntityQuery.ts";

interface ComponentFieldMeta {
    name: string;
    type: string;
    offset: number;
}


interface ComponentMetadata {
    [componentName: string]: ComponentMeta;
}

interface WudgineBridge {
    getContiguousBuffers: (componentFullNames: string[]) => any;
    componentMetadata: ComponentMetadata;
    onAppReady: () => void;
    ECS: {
        AddSystem: (systemInstance: any, systemFullName: string, jsonDependencies: any) => void;
    }
}

interface Wudgine {
    UpdateUI: (deltaTime: number) => void;
    WudgineRuntime: any; // Используем `?` потому что оно может быть пустым,
    isRunningInWudgineEngine: () => boolean;
    log: (message: string) => void;
}

interface EditorHost {
    OpenPlugin: (id: string, url: string, rect: any) => void;
}

interface ProjectApp {
    CreateProject: () => void;
}

declare global {
    interface ComponentMeta {
        size: number;
        fields: ComponentFieldMeta[];
        toString: (c: any) => string;
    }
    interface Window {
        Wudgine: Wudgine;
        WudgineBridge?: WudgineBridge;
        EditorHost: EditorHost;
        ProjectApp: ProjectApp;
    }
}