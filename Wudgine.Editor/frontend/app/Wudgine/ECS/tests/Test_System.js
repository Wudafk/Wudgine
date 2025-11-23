"use strict";
var __extends = (this && this.__extends) || (function () {
    var extendStatics = function (d, b) {
        extendStatics = Object.setPrototypeOf ||
            ({ __proto__: [] } instanceof Array && function (d, b) { d.__proto__ = b; }) ||
            function (d, b) { for (var p in b) if (Object.prototype.hasOwnProperty.call(b, p)) d[p] = b[p]; };
        return extendStatics(d, b);
    };
    return function (d, b) {
        if (typeof b !== "function" && b !== null)
            throw new TypeError("Class extends value " + String(b) + " is not a constructor or null");
        extendStatics(d, b);
        function __() { this.constructor = d; }
        d.prototype = b === null ? Object.create(b) : (__.prototype = b.prototype, new __());
    };
})();
Object.defineProperty(exports, "__esModule", { value: true });
var iSystem_1 = require("../include/api/iSystem");
var Test_System;
(function (Test_System) {
    // Define your components and other types as usual.
    var Position = /** @class */ (function () {
        function Position() {
        }
        return Position;
    }());
    var Velocity = /** @class */ (function () {
        function Velocity() {
        }
        return Velocity;
    }());
    var Entity = /** @class */ (function () {
        function Entity() {
        }
        return Entity;
    }());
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
    var MyMovementSystem = /** @class */ (function (_super) {
        __extends(MyMovementSystem, _super);
        function MyMovementSystem() {
            return _super !== null && _super.apply(this, arguments) || this;
        }
        MyMovementSystem.prototype.Update = function (pos, vel) {
            pos.x += vel.x;
            pos.y += vel.y;
        };
        return MyMovementSystem;
    }((0, iSystem_1.iSystem)({
        args: [Number],
        components: [Position, Velocity]
    })));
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
    var MyPhysicsSystem = /** @class */ (function (_super) {
        __extends(MyPhysicsSystem, _super);
        function MyPhysicsSystem() {
            return _super !== null && _super.apply(this, arguments) || this;
        }
        MyPhysicsSystem.prototype.Update = function (deltaTime, pos, vel) {
            pos.x += vel.x * deltaTime;
            pos.y += vel.y * deltaTime;
        };
        return MyPhysicsSystem;
    }((0, iSystem_1.iSystem)({
        args: [Number],
        components: [Position, Velocity]
    })));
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
    var MyFullSystem3 = /** @class */ (function (_super) {
        __extends(MyFullSystem3, _super);
        function MyFullSystem3() {
            return _super !== null && _super.apply(this, arguments) || this;
        }
        MyFullSystem3.prototype.Update = function (deltaTime, entity, vel, pos) {
            pos.x += vel.x * deltaTime;
            pos.y += vel.y * deltaTime;
        };
        return MyFullSystem3;
    }((0, iSystem_1.iSystem)({
        args: [Number, Entity],
        components: [Velocity, Position]
    })));
    function run() {
        var entityManager = new EntityManager();
        entityManager.AddSystem();
    }
})(Test_System || (Test_System = {}));
