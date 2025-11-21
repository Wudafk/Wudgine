"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.SystemGroup = void 0;
var IBaseSystemGroup = /** @class */ (function () {
    function SystemGroup() {
    }
    SystemGroup.prototype.Update = function (deltaTime) {
        for (var systemUpdateDelegates in this.m_updateDelegates) {
            systemUpdateDelegates(deltaTime);
        }
    };
    SystemGroup.prototype.AddSystemDelegate = function (systemInstance, delegate) {
        this.m_updateDelegates.push(delegate);
        this.m_systemInstances.push(systemInstance);
    };
    return SystemGroup;
}());
exports.SystemGroup = IBaseSystemGroup;
