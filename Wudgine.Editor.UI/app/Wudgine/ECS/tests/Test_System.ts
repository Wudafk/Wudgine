import {f, iSystem} from "Wudgine/ECS/api/iSystem.ts"
import {Entity} from "Wudgine/ECS/Entity.ts";
import {iComponentData} from "Wudgine/ECS/api/iComponentData.ts";


namespace Test_System {

// Define your components and other types as usual.

    class Position extends iComponentData("Position") {
        x: number = 0; y: number = 0;
    }

    class Velocity extends iComponentData("Velocity") {
        x: number = 0; y: number = 0;
    }

// Case 1: Just components (no deltaTime or Entity).
// TArgs is an empty tuple: [].
// TComponents is a tuple of [Position, Velocity].
//     class MyMovementSystem2 extends iSystem<{
//         args: [],
//         components: [Position, Velocity]
//     }> {
//         override Update(pos: Position, vel: Velocity): void {
//             pos.x += vel.x;
//             pos.y += vel.y;
//         }
//     }

    class MyMovementSystem extends iSystem({
        filter: {
            With: f(Position, Velocity),
        },
    }) {
        override Update(deltaTime: number, entity: Entity, pos: Position, vel: Velocity): void {
            pos.x += vel.x;
            pos.y += vel.y;
        }
    }

// Case 2: deltaTime and components.
// TArgs is a tuple with one number: [number].
// TComponents is a tuple of [Position, Velocity].
//     class MyPhysicsSystem extends iSystem<{
//         args: [Number],
//         components: [Position, Velocity]
//     }> {
//         override Update(deltaTime: number, pos: Position, vel: Velocity): void {
//             pos.x += vel.x * deltaTime;
//             pos.y += vel.y * deltaTime;
//         }
//     }

    class MyPhysicsSystem extends iSystem({
        filter: {
            With: f(Position, Velocity),
        },
    }) {
        override Update(deltaTime: number, entity: Entity, pos: Position, vel: Velocity): void {
            pos.x += vel.x * deltaTime;
            pos.y += vel.y * deltaTime;
        }
    }

// Case 3: All arguments (deltaTime, Entity, and components).
// TArgs is a tuple with a number and an Entity: [number, Entity].
// TComponents is a tuple of [Position, Velocity].

// Now, define your system in a single, clean block.
//     class MyFullSystem extends iSystem({
//         args: [Number, Entity],
//         components: [Velocity, Position]
//     }) {
//         override Update(deltaTime: number, entity: Entity, vel: Velocity, pos: Position): void {
//             pos.x += vel.x * deltaTime;
//             pos.y += vel.y * deltaTime;
//         }
//     }


    class MyFullSystem3 extends iSystem({
        filter: {
            With: f(Velocity, Position),
        },
    }) {
        override Update(deltaTime: number, entity: Entity, vel: Velocity, pos: Position): void {
            pos.x += vel.x * deltaTime;
            pos.y += vel.y * deltaTime;
        }
    }



// function run() {
//     const entityManager = new EntityManager();
//     entityManager.AddSystem<MyFullSystem>();
// }

}