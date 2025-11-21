

import {type DeepMerge, type SystemDependencies} from "Wudgine/ECS/api/iSystem.ts";
import {iBaseSystemGroup} from "Wudgine/ECS/SystemGroup/iBaseSystemGroup.ts";

export abstract class BaseSystemGroup<T extends SystemDependencies, TName extends string> extends iBaseSystemGroup {
    //@ts-ignore
    public readonly id: TName;

    public readonly dependencies: T;

    constructor(dependencies: T) {
        super();
        // super(dependencies.filter as EntityQueryFilter);
        this.dependencies = dependencies;
    }

    // override Update(
    //     deltaTime: number,
    //     systemState: SystemState
    // ): void;
}


// export function iSystemGroup(): abstract new (systemGroupClass: new () => {}, systemGroupName: string) => BaseSystemGroup<{}>; // Возвращает BaseSystemGroup с пустым объектом зависимостей

export function iSystemGroup<TName extends string, T extends any[]>(name: TName, ...args: T): abstract new (systemGroupClass: new () => {}, systemGroupName: string) => BaseSystemGroup<DeepMerge<T>, TName> {
    const dependencies = args.reduce((acc, current) => Object.assign(acc, current), {}) as DeepMerge<T>;

    class GeneratedSystemGroup extends BaseSystemGroup<DeepMerge<T>, TName> {
        public static readonly dependencies = dependencies;

        public static readonly id: TName = name;
        public override readonly id: TName = name;
        // public static readonly id: TName = name; // <-- Made id a static property
        // public override readonly id: TName = name;

        constructor(systemGroupClass: new () => {}, systemGroupName: string) {
            super(dependencies);
            console.log("1 hm systemGroupName = " + systemGroupName)
            //@ts-ignore
            // this.id = systemGroupName;
            // GeneratedSystemGroup.id = systemGroupName;
            console.log("1 hm GeneratedSystemGroup.id = " + GeneratedSystemGroup.id)

            // this.id = systemGroupName;
        }

        // override Update(
        //     deltaTime: number,
        //     systemState: SystemState
        // ): void;
    }
    return GeneratedSystemGroup;
}


export function SystemGroup<TName extends string, T extends any[]>(name: TName, ...args: T): new (systemGroupName: string) => BaseSystemGroup<{}, TName> { // Передаем пустой массив типов
    class GeneratedSystemGroup extends iSystemGroup(name, args) {
        public override readonly id: TName = name;
        constructor(systemGroupName: string) {
            class DefaultGroup {};
            let systemGroupClass: new () => {} = DefaultGroup;
            super(systemGroupClass, systemGroupName);
        }
    }
    return GeneratedSystemGroup;
}

export function CreateDefaultSystemGroup(systemGroupName: string): BaseSystemGroup<{}, string> { // Передаем пустой массив типов
    // class GeneratedSystemGroup extends iSystemGroup(args) {
    //     constructor(systemGroupName: string) {
    //         class DefaultGroup {};
    //         let systemGroupClass: new () => {} = DefaultGroup;
    //         super(systemGroupClass, systemGroupName);
    //     }
    // }
    return new (SystemGroup(systemGroupName))(systemGroupName);
}