export type ComponentClass = {
    id: any; // <-- This string-based IDs
    new(...args: any[]): any;
};

export abstract class iBaseComponentData<T extends string> {
    public abstract readonly id: T;
}

export function iComponentData<T extends string>(
    name: T,
) {
    abstract class iConcreteComponentData extends iBaseComponentData<T> {
        public static readonly id: T = name; // <-- Made id a static property
        public override readonly id: T = name;
    }
    return iConcreteComponentData;
}