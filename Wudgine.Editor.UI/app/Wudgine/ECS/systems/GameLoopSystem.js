"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
var World_1 = require("../World");
var GameLoopSystem = /** @class */ (function () {
    function GameLoopSystem(m_world) {
        this.m_world = m_world;
    }
    GameLoopSystem.prototype.dispose = function () { };
    GameLoopSystem.prototype.Run = function (onUpdate) {
        this.m_onUpdate = onUpdate;
    };
    GameLoopSystem.prototype.Tick = function (deltaTime) {
        this.m_world.Update(deltaTime);
        if (this.m_onUpdate) {
            this.m_onUpdate(deltaTime);
        }
    };
    GameLoopSystem.prototype.RequestQuit = function () {
    };
    return GameLoopSystem;
}());
var world = new World_1.World();
var gameLoop = new GameLoopSystem(world);
function mainLoop() {
    gameLoop.Tick(16);
    requestAnimationFrame(mainLoop);
}
mainLoop();
