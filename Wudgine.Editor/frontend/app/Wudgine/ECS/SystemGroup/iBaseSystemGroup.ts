import {type DeltaTime} from "Wudgine/ECS/types/DeltaTime.ts";
import {Filter, iBaseSystem, iSystem} from "Wudgine/ECS/api/iSystem.ts";
import {SystemState} from "Wudgine/ECS/SystemState.ts";

type SystemDelegateFunction = (deltaTime: number, ...args: any[]) => void; // ReturnType

export class iBaseSystemGroup {
    constructor() {
    }


    private readonly m_updateDelegates: Array<SystemDelegateFunction> = [];
    private readonly m_systemInstances: Array<iBaseSystem> = [];
    Update(deltaTime: number, systemState: SystemState) {
        window.Wudgine.log("SystemGroup::Update: deltaTime = " + deltaTime);

        for (const i in this.m_updateDelegates) {
            window.Wudgine.log("1 SystemGroup::Update: deltaTime = " + deltaTime + "; i + " + i);

            const systemUpdateDelegates = this.m_updateDelegates[i]!;
            window.Wudgine.log("2 SystemGroup::Update: deltaTime = " + deltaTime + "; i + " + i);
            window.Wudgine.log("2-1 SystemGroup::Update: deltaTime = " + deltaTime + "; systemUpdateDelegates + " + systemUpdateDelegates);

            systemUpdateDelegates(deltaTime);
            window.Wudgine.log("3 SystemGroup::Update: deltaTime = " + deltaTime + "; i + " + i);

        }
    }

    AddSystemDelegate(systemInstance: iBaseSystem, delegate: SystemDelegateFunction, systemState: SystemState) {
        //@ts-ignore
        systemInstance.OnCreate_Internal(systemState);
        systemInstance.OnCreate(systemState);

        this.m_updateDelegates.push(delegate);
        this.m_systemInstances.push(systemInstance);
    }

    RemoveSystemDelegate(systemInstance: iBaseSystem, systemState: SystemState) {
        // Вызов OnDestroy должен происходить до удаления
        systemInstance.OnDestroy(systemState);

        // 1. Находим индекс systemInstance в массиве
        const index = this.m_systemInstances.indexOf(systemInstance);

        // 2. Если элемент найден (индекс не -1), удаляем его из обоих массивов
        if (index > -1) {
            // Удаляем один элемент, начиная с найденного индекса
            this.m_systemInstances.splice(index, 1);
            this.m_updateDelegates.splice(index, 1);
        }
    }
}