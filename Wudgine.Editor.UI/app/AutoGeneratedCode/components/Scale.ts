import {iComponentData} from "Wudgine/ECS/api/iComponentData.ts";

export class Scale extends iComponentData("ECS::Scale") {
    x: number = 0.0;
    y: number = 0.0;
    z: number = 0.0;
}


// // Add a generic type T, constrained to string.
// // This forces any class that inherits this to provide a specific string literal for `id`.
// export abstract class iComponentData<T extends string> {
//     public abstract readonly id: T;
// }
//
// // ✅ Correct: No error, because the inferred type of "Velocity" is the literal "Velocity"
// // which matches the generic type constraint.
// export class Velocity extends iComponentData<"Velocity"> {
//     public readonly id = "Velocity";
// }
//
// // ❌ Incorrect: This will now throw an error!
// // The explicit type annotation `string` is a broader type than the literal "Velocity",
// // so TypeScript will complain.
// export class Velocity2 extends iComponentData<"Velocity"> {
//     public readonly id = "Velocity";
// }