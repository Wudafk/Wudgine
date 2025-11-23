import {EntityManager} from "Wudgine/ECS/EntityManager.ts";
import {EntityIterator} from "Wudgine/ECS/EntityIterator.ts";
import {Entity} from "Wudgine/ECS/Entity.ts";
import {getEntityIterator} from "Wudgine/ECS/EntityIterator.ts";
import {type EntityQueryFilter} from "Wudgine/ECS/EntityQuery.ts";

type EachCallback = (index: number, entity: Entity, ...components: any[]) => void;

export class EntityView {
    constructor(private readonly m_entityManager: EntityManager,
                private readonly m_filter: EntityQueryFilter
    ) {
        // console.warn("HMhm components = ", componentsTypeNames)
        //todo:
        //this.m_componentTypeNames = componentTypes.map(comp => comp.name);
    }

    public get count(): number {
        const iterator = this.getIterator();
        return iterator.count();
    }

    public get filter(): EntityQueryFilter {
        return this.m_filter;
    }

    /**
     * @brief A convenient, user-friendly iteration method.
     * It handles the iterator logic internally.
     */
    public Each(callback: EachCallback): void {
        const iterator = this.getIterator();

        while (iterator.hasNext()) {
            callback(iterator.index, iterator.entity, ...iterator.components);
            iterator.next();
        }
    }

    /**
     * @brief Returns a low-level, high-performance iterator.
     * This is intended for use in hot loops like the SystemManager's update loop.
     */
    public getIterator(): EntityIterator {
        return getEntityIterator(this.m_filter);
    }

    [Symbol.iterator](): Iterator<[Entity, ...any[]]> {
        const iterator = this.getIterator();

        // Создаём объект результата ОДИН раз
        // const resultObject: IteratorResult<[Entity, ...any[]]> = {
        //     done: false,
        //     value: [] as any
        // };
        const resultObject: { done: boolean, value?: [Entity, ...any[]] } = {
            done: false,
            value: [] as any
        };

        return {
            next(): IteratorResult<[Entity, ...any[]]> {
                if (!iterator.hasNext()) {
                    // В конце итерации возвращаем объект с done: true
                    resultObject.done = true;
                    resultObject.value = undefined;
                    return resultObject as IteratorResult<[Entity, ...any[]]>;
                }

                // Получаем текущие значения
                const entity = iterator.entity;
                const components = iterator.components;

                // Переиспользуем тот же самый массив, чтобы избежать выделения памяти
                const valueArray = resultObject.value as any[];
                valueArray[0] = entity;
                // Сбрасываем массив и заполняем его новыми данными, чтобы избежать выделения памяти
                valueArray.length = 1;
                valueArray.push(...components);

                // Передвигаем итератор для следующего вызова
                iterator.next();

                // Возвращаем тот же самый объект результата
                return resultObject as IteratorResult<[Entity, ...any[]]>;
            }
        };
    }

    // You can also add begin/end methods here for a more C++-like API.
}
