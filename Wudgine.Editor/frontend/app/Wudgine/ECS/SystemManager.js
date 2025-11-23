"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.SystemManager = void 0;
var ModuleMetaDataComponents_1 = require("./ModuleMetaDataComponents");
var Entity_1 = require("./Entity");
var SystemManager = /** @class */ (function () {
    // private _registeredSystems: Map<string, any> = new Map<string, any>();
    function SystemManager(m_entityManager) {
        this.m_entityManager = m_entityManager;
        // The key is a constructor function, and the value is an instance of the class.
        this._registeredSystems = new Map();
    }
    SystemManager.prototype.Update = function (deltaTime) {
    };
    SystemManager.prototype._RegisterSystem = function (systemInstance, systemFullName) {
        var _this = this;
        var retrievedSystem = this._registeredSystems.get(systemFullName);
        if (retrievedSystem)
            return;
        var _a = systemInstance.getDependencies(), args = _a.args, components = _a.components;
        var componentTypeNames = components.map(function (dep) { return dep.name; });
        // Create the anonymous wrapper function (the closure)
        var systemUpdateWrapper = function (deltaTime, entity) {
            var buffers = window.getContiguousBuffers(componentTypeNames);
            var argsToPass = [];
            // 1. Prepare fixed arguments (like deltaTime and Entity)
            for (var _i = 0, args_1 = args; _i < args_1.length; _i++) {
                var argType = args_1[_i];
                if (argType === Entity_1.Entity) {
                    argsToPass.push(entity.id);
                }
                else if (argType === Number) {
                    argsToPass.push(deltaTime);
                }
            }
            // 2. Prepare component proxies
            for (var _a = 0, componentTypeNames_1 = componentTypeNames; _a < componentTypeNames_1.length; _a++) {
                var compType = componentTypeNames_1[_a];
                var componentName = compType.name;
                var data = _this.m_entityManager.getComponentData(entity.id, componentName);
                var proxy = (0, ModuleMetaDataComponents_1.getComponentProxy)(componentName, data.dataView, data.offset);
                argsToPass.push(proxy);
            }
            // 3. Call the system's update method with the prepared arguments
            systemInstance.Update.apply(systemInstance, argsToPass);
        };
        // Push the prepared function into our list of runnable systems
        this._registeredSystems.set(systemFullName, systemUpdateWrapper);
    };
    SystemManager.prototype._AddSystemToHierarchy = function (systemInstance, systemFullName) {
        var systemDelegate = this._registeredSystems.get(systemFullName);
        this.m_rootGroup.AddSystemDelegate(systemInstance, systemDelegate);
    };
    SystemManager.prototype.AddSystem = function (systemInstance, systemFullName) {
        this._RegisterSystem(systemInstance, systemFullName);
        this._AddSystemToHierarchy(systemInstance, systemFullName);
    };
    return SystemManager;
}());
exports.SystemManager = SystemManager;
