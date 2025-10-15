import {type DeltaTime} from "Wudgine/ECS/types/DeltaTime.ts";
import {SystemGroup, iSystemGroup, CreateDefaultSystemGroup} from "Wudgine/ECS/SystemGroup/iSystemGroup.ts";
import {SystemState} from "Wudgine/ECS/SystemState.ts";
import {Entity} from "Wudgine/ECS/Entity.ts";
import {iBaseSystem, type SystemDependencies} from "Wudgine/ECS/api/iSystem.ts";
import {EntityManager} from "Wudgine/ECS/EntityManager.ts";
import {EntityView} from "Wudgine/ECS/EntityView.ts";
import type {EntityQueryFilter} from "Wudgine/ECS/EntityQuery.ts";
import {iBaseSystemGroup} from "Wudgine/ECS/SystemGroup/iBaseSystemGroup.ts";

export class SystemManager {
    private m_rootGroup: iBaseSystemGroup = CreateDefaultSystemGroup("RootGroup");
    // The key is a constructor function, and the value is an instance of the class.
    private _registeredSystems: Map<String, any> = new Map();
    // private _registeredSystems: Map<string, any> = new Map<string, any>();

    //@ts-ignore
    private m_systemStateInCurrentFrame: SystemState = null;

    constructor(private readonly m_entityManager: EntityManager) {
    }

    Update(deltaTime: DeltaTime) {
        this.m_rootGroup.Update(deltaTime, this._getCurrentSystemState());
    }

    private _createSystemState(): SystemState {
        return new SystemState(
            this,
            this.m_entityManager,
        );
    }

    private _getCurrentSystemState() {
        if (!this.m_systemStateInCurrentFrame) {
            this.m_systemStateInCurrentFrame = this._createSystemState();
        }
        return this.m_systemStateInCurrentFrame;
    }

    private _RegisterSystem<TSystem extends iBaseSystem>(systemInstance: iBaseSystem, systemFullName: String) {
        const retrievedSystem = this._registeredSystems.get(systemFullName);
        if (retrievedSystem) return;
        // const { components } = systemInstance.getDependencies();

        const getCurrentSystemState = this._getCurrentSystemState.bind(this);

        const systemUpdateWrapper = (deltaTime: number) => {
            const entityQueryFilter: EntityQueryFilter = systemInstance["m_entityQueryFilter"];

            const noComponents = !(entityQueryFilter.With?.length);

            if (noComponents) {
                systemInstance.Update(
                    deltaTime,
                    getCurrentSystemState()
                );
            } else {
                const view: EntityView = new EntityView(getCurrentSystemState().entityManager, entityQueryFilter);

                // 2. Get the high-performance iterator from the view.
                const iterator = view.getIterator();

                // 3. The final, clean, and blazingly fast loop.
                while (iterator.hasNext()) {
                    systemInstance.Update(
                        deltaTime,
                        getCurrentSystemState(),
                        iterator.entity,
                        ...iterator.components
                    );
                    iterator.next();
                }
            }
        };

        // Push the prepared function into our list of runnable systems
        this._registeredSystems.set(systemFullName, systemUpdateWrapper);
    }

    private _AddSystemToHierarchy<TSystem extends iBaseSystem>(systemInstance: TSystem, systemFullName: string) {
        const systemDelegate = this._registeredSystems.get(systemFullName);

        this.m_rootGroup.AddSystemDelegate(systemInstance, systemDelegate, this._getCurrentSystemState());
    }

    private ConvertDependenciesToString(dependencies: SystemDependencies): any {
        let jsonDependencies: any = {};
        if (dependencies.filter) {
            let jsonFilter: any = {};
            if (dependencies.filter.With) {
                jsonFilter["With"] = [];
                for (const dep of dependencies.filter.With) {
                    jsonFilter["With"].push(dep.id);
                }
            }
            if (dependencies.filter.Exclude) {
                jsonFilter["Exclude"] = [];
                for (const dep of dependencies.filter.Exclude) {
                    jsonFilter["Exclude"].push(dep.id);
                }
            }
            if (dependencies.filter.Any) {
                jsonFilter["Any"] = [];
                for (const dep of dependencies.filter.Any) {
                    jsonFilter["Any"].push(dep.id);
                }
            }
            if (dependencies.filter.Tag) {
                jsonFilter["Tag"] = [];
                for (const dep of dependencies.filter.Tag) {
                    jsonFilter["Tag"].push(dep.id);
                }
            }
            jsonDependencies["Filter"] = jsonFilter;
        }
        if (dependencies.sorting) {
            let jsonSorting: any = {};

            if (dependencies.sorting.UpdateInGroup) {
                jsonSorting["UpdateInGroup"] = dependencies.sorting.UpdateInGroup.id;
                console.log("4 hm dependencies.sorting.UpdateInGroup.id = " + dependencies.sorting.UpdateInGroup)
                console.log("5 hm dependencies.sorting.UpdateInGroup.id = " + dependencies.sorting.UpdateInGroup.id)
                console.log("=6 hm dependencies.sorting.UpdateInGroup.id = " + jsonSorting["UpdateInGroup"])

            }

            if (dependencies.sorting.UpdateAfter) {
                jsonSorting["UpdateAfter"] = [];
                for (const dep of dependencies.sorting.UpdateAfter) {
                    jsonSorting["UpdateAfter"].push(dep.id);
                }
            }

            if (dependencies.sorting.UpdateBefore) {
                jsonSorting["UpdateBefore"] = [];
                for (const dep of dependencies.sorting.UpdateBefore) {
                    jsonSorting["UpdateBefore"].push(dep.id);
                }
            }

            jsonDependencies["Sorting"] = jsonSorting;
        }
        if (dependencies.Fps) {
            jsonDependencies["Fps"] = dependencies.Fps;
        }

        console.log("7 hm jsonDependencies = " + JSON.stringify(jsonDependencies))

    }

    AddSystem<TSystem extends iBaseSystem>(systemInstance: TSystem, systemFullName: string) {
        const isMock = !window.Wudgine.isRunningInWudgineEngine;
        // if (isMock) {
            this._RegisterSystem<TSystem>(systemInstance, systemFullName);
            this._AddSystemToHierarchy<TSystem>(systemInstance, systemFullName);
        // } else {
        //     const jsonDependencies = this.ConvertDependenciesToString(systemInstance.dependencies);
        //     console.log("from JS AddSystem");
        //     window.WudgineBridge?.ECS.AddSystem(systemInstance, systemFullName, jsonDependencies);
        // }
        //TODO: это условие нужно чтобы активировать новый способ общения ECS между C++ и TS
    }
}