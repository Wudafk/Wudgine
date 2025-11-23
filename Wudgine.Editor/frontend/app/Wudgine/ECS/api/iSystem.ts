import type {Entity} from "Wudgine/ECS/Entity.ts";
import {EntityQuery, type EntityQueryFilter} from "Wudgine/ECS/EntityQuery.ts";
import {SystemState} from "Wudgine/ECS/SystemState.ts";
import {iComponentData} from "./iComponentData.ts";

export type ComponentClass = new (...args: any[]) => any;
export type SystemGroupClass = {
    new(...args: any[]): any;
};

type MapToTupleOfInstances<T extends (new (...args: any[]) => any)[]> = {
    [K in keyof T]: T[K] extends new (...args: any[]) => infer C ? C : never;
};

type MapToUnionOfInstances<T extends (new (...args: any[]) => any)[]> =
    T extends (new (...args: any[]) => infer C)[] ? C : never;

export interface SortingConfig {
    UpdateInGroup?: SystemGroupClass;
    UpdateAfter?: SystemGroupClass[];
    UpdateBefore?: SystemGroupClass[];
}

export interface SystemGroupDependencies {
    sorting?: SortingConfig;
    Fps?: number;
}

// export interface FilterConfig {
//     With?: ComponentClass[];
//     Exclude?: ComponentClass[];
//     Any?: ComponentClass[];
//     Shared?: ComponentClass[];
// }

export interface ReactiveFilterConfig {
    Changed?: ComponentClass[];
}

export interface SystemDependencies extends SystemGroupDependencies {
    filter?: EntityQueryFilter;
    reactiveFilter?: ReactiveFilterConfig;
}

export abstract class iBaseSystem {
    protected readonly m_entityQueryFilter: EntityQueryFilter;

    constructor(public readonly dependencies: SystemDependencies) {
        this.m_entityQueryFilter = dependencies.filter as EntityQueryFilter;
    }

    abstract Update(...args: any[]): void;

    private OnCreate_Internal(systemState: SystemState): void {
        // const query = new EntityQuery();
        // if (this.m_entityQueryFilter.With && this.m_entityQueryFilter.With.length > 0) {
        //     query.With(...this.m_entityQueryFilter.With);
        // }
        // if (this.m_entityQueryFilter.Exclude && this.m_entityQueryFilter.Exclude.length > 0) {
        //     query.Exclude(...this.m_entityQueryFilter.Exclude);
        // }
        // if (this.m_entityQueryFilter.Any && this.m_entityQueryFilter.Any.length > 0) {
        //     query.Any(...this.m_entityQueryFilter.Any);
        // }
        // this.m_entityQueryFilter = query.Build();
    }

    OnCreate(systemState: SystemState): void {
        this.OnCreate_Internal(systemState);
    }

    OnDestroy(systemState: SystemState): void {}
}

export abstract class BaseSystem<T extends SystemDependencies> extends iBaseSystem {
    constructor(dependencies: T) {
        super(dependencies);
    }

    abstract override Update(
        ...args: ComponentArgs<T>
    ): void;
}

type GetWithFilter<T extends SystemDependencies> = NonNullable<T['filter']>['With'] extends (new (...args: any[]) => any)[]
    ? NonNullable<T['filter']>['With']
    : [];
type GetAnyFilter<T extends SystemDependencies> = NonNullable<T['filter']>['Any'] extends (new (...args: any[]) => any)[]
    ? NonNullable<T['filter']>['Any']
    : [];

type ComponentArgs<T extends SystemDependencies> =
    [
        deltaTime: number,
        systemState: SystemState,
        entity: Entity,
        ...components: MapToTupleOfInstances<GetWithFilter<T>>,
        // ...optionalComponents: MapToUnionOfInstances<GetAnyFilter<T>>[]
    ];

export function UpdateInGroup(group: SystemGroupClass) { return { UpdateInGroup: group }; }
export function Sorting(...args: any[]) { return { sorting: Object.assign({}, ...args) as SortingConfig }; }
export function UpdateAfter(...args: SystemGroupClass[]) { return { UpdateAfter: args }; }
export function UpdateBefore(...args: SystemGroupClass[]) { return { UpdateBefore: args }; }

type MergeObjects<T extends any[]> = T extends [infer First, ...infer Rest]
    ? First extends EntityQueryFilter
        ? (First & MergeObjects<Rest>)
        : {}
    : {};

export function Filter<T extends (Partial<EntityQueryFilter>)[]>(...args: T): { filter: MergeObjects<T> } {
    const filter: any = {};
    for (const arg of args) {
        if (arg.With) filter.With = (filter.With || []).concat(arg.With);
        if (arg.Exclude) filter.Exclude = (filter.Exclude || []).concat(arg.Exclude);
        if (arg.Any) filter.Any = (filter.Any || []).concat(arg.Any);
        if (arg.Shared) filter.Shared = (filter.Shared || []).concat(arg.Shared);
    }
    return { filter };
}
export function With<T extends ComponentClass[]>(...args: T) { return { With: args }; }
export function Exclude<T extends ComponentClass[]>(...args: T) { return { Without: args }; }
export function Any<T extends ComponentClass[]>(...args: T) { return { Any: args }; }
export function Tag<T extends ComponentClass[]>(...args: T) { return { Shared: args }; }
export function Fps(hz: number) { return { Frequency: hz }; }

export type DeepMerge<T extends any[]> = T extends [infer First, ...infer Rest]
    ? First & DeepMerge<Rest>
    : {};

export function iSystem<T extends any[]>(...args: T): abstract new () => BaseSystem<DeepMerge<T>> {
    const dependencies = args.reduce((acc, current) => Object.assign(acc, current), {}) as DeepMerge<T>;

    abstract class GeneratedSystem extends BaseSystem<DeepMerge<T>> {
        public static readonly dependencies = dependencies;

        constructor() {
            super(dependencies);
        }

        abstract override Update(
            ...args: ComponentArgs<DeepMerge<T>>
        ): void;
    }
    return GeneratedSystem;
}