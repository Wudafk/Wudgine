"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.World = void 0;
var SystemManager_1 = require("./SystemManager");
var EntityManager_1 = require("./EntityManager");
var World = /** @class */ (function () {
    function World() {
        this.m_entityManager = new EntityManager_1.EntityManager();
        this.m_systemManager = new SystemManager_1.SystemManager(this.m_entityManager);
    }
    World.prototype.Update = function (deltaTime) {
        this.m_systemManager.Update(deltaTime);
    };
    return World;
}());
exports.World = World;
