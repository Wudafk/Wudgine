import { EntityManager } from "Wudgine/ECS/EntityManager.ts";
import { Entity } from "Wudgine/ECS/Entity.ts";
import {EntityView} from "Wudgine/ECS/EntityView.ts";
import {type ComponentClass} from "Wudgine/ECS/api/iComponentData.ts";

type EachCallback = (entity: Entity, ...components: any[]) => void;
type EntityBuffers = { [key: string]: any, entities: number[] };

export type EntityQueryFilter = {
    With?: ComponentClass[];
    Exclude?: ComponentClass[];
    Any?: ComponentClass[];
    Tag?: ComponentClass[];
    Shared?: ComponentClass[];
}

export class EntityQuery {
    private readonly m_queryFilters: EntityQueryFilter = {
        With: [],
        Exclude: [],
        Any: [],
        Tag: [],
        Shared: [],
    }

    constructor() {
    }

    With(...components: ComponentClass[]): this {
        // this.m_filters.with.push(...components.map(comp => comp.id));
        this.m_queryFilters.With?.push(...components);
        return this;
    }

    Exclude(...components: ComponentClass[]): this {
        // this.m_filters.Exclude.push(...components.map(comp => comp.id));
        this.m_queryFilters.Exclude?.push(...components);
        return this;
    }

    Any(...components: ComponentClass[]): this {
        // this.m_filters.any.push(...components.map(comp => comp.id));
        this.m_queryFilters.Any?.push(...components);
        return this;
    }

    // /**
    //  * @brief Build is just a part of the builder pattern. It returns the query instance itself.
    //  */
    // Build(): EntityView {
    //     return this;
    // }

    /**
     * @brief Builds and returns a fully functional EntityView.
     */
    public Build(): EntityQueryFilter {
        return this.m_queryFilters;
    }

    // /**
    //  * @brief Iterates over entities matching the query and calls the callback.
    //  * @param callback The function to call for each entity.
    //  * @param providedBuffers (Optional) Pre-fetched buffers to optimize the call.
    //  */
    // Each(deltaTime: number, callback: EachCallback, providedBuffers?: EntityBuffers): void {
    //     let buffers: EntityBuffers;
    //
    //     // Определяем, откуда брать данные:
    //     // 1. Из переданных буферов (оптимизированный путь для SystemManager).
    //     // 2. Или запрашиваем их у C++ сами (удобный путь для пользователя).
    //     if (providedBuffers) {
    //         buffers = providedBuffers;
    //     } else {
    //         // Внимание: Этот путь медленнее!
    //         buffers = window.getContiguousBuffers(...this.m_componentTypeNames);
    //     }
    //
    //     const allEntityIds = buffers["entities"];
    //
    //     if (!allEntityIds || allEntityIds.length === 0) {
    //         return;
    //     }
    //
    //     const componentData = this.m_componentTypeNames.map(compTypeName => {
    //         const dataBuffer = buffers[compTypeName];
    //         const offsets = buffers["offsets_" + compTypeName];
    //         const dataView = dataBuffer ? new DataView(dataBuffer.buffer) : null;
    //         return { name: compTypeName, offsets, dataView };
    //     });
    //
    //     // for (let i = 0; i < allEntityIds.length; i++) {
    //     //     const currentEntity = allEntityIds[i];
    //     //     const argsToPass = [currentEntity];
    //     //
    //     //     for (const comp of componentData) {
    //     //         const entityDataOffset = comp.offsets[i];
    //     //         if (entityDataOffset !== undefined) {
    //     //             const proxy = getComponentProxy(comp.name, comp.dataView, entityDataOffset);
    //     //             argsToPass.push(proxy);
    //     //         } else {
    //     //             argsToPass.push(null);
    //     //         }
    //     //     }
    //     //     // @ts-ignore
    //     //     callback(...argsToPass);
    //     // }
    //
    //     // 2. Создаем один большой плоский массив со всеми аргументами.
    //     const numberOfComponents = componentTypeNames.length;
    //     const argsPerEntity = 2 + numberOfComponents; // deltaTime, entity, plus components
    //     const allArgsToPass = new Array(allEntityIds.length * argsPerEntity);
    //
    //     for (let i = 0; i < allEntityIds.length; i++) {
    //         const currentEntity = allEntityIds[i];
    //
    //         // Вычисляем начальный индекс для аргументов текущей сущности.
    //         const baseIndex = i * argsPerEntity;
    //
    //         // 3. Заполняем плоский массив.
    //         allArgsToPass[baseIndex] = deltaTime;
    //         allArgsToPass[baseIndex + 1] = currentEntity;
    //
    //         for (let j = 0; j < numberOfComponents; j++) {
    //             const comp = componentData[j]!;
    //             const entityDataOffset = comp.offsets[i];
    //
    //             if (entityDataOffset !== undefined) {
    //                 const proxy = getComponentProxy(comp.name, comp.dataView, entityDataOffset);
    //                 allArgsToPass[baseIndex + 2 + j] = proxy;
    //             } else {
    //                 allArgsToPass[baseIndex + 2 + j] = null;
    //             }
    //         }
    //     }
    //
    //     // 4. Основной цикл: он теперь невероятно быстрый!
    //     for (let i = 0; i < allEntityIds.length; i++) {
    //         const baseIndex = i * argsPerEntity;
    //
    //         // Просто "отрезаем" нужный кусок массива и передаем его.
    //         const argsForCurrentEntity = allArgsToPass.slice(baseIndex, baseIndex + argsPerEntity);
    //
    //         systemInstance.Update(...argsForCurrentEntity);
    //     }
    // }
}