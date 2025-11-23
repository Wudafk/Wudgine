"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.EntityManager = void 0;
var EntityManager = /** @class */ (function () {
    function EntityManager() {
    }
    // A helper to get the DataView and byte offset for a specific entity's component.
    EntityManager.prototype.getComponentData = function (entityId, componentName) {
        var componentBuffer = this.componentBuffers.get(componentName);
        if (!componentBuffer)
            return null;
        var dataView = new DataView(componentBuffer);
        var entityIndex = this.entities.indexOf(entityId);
        // This is a simplified calculation. In a real ECS, you'd need
        // component-specific size and layout information.
        var componentSize = componentMetadata[componentName].size;
        var offset = entityIndex * componentSize;
        return { dataView: dataView, offset: offset };
    };
    return EntityManager;
}());
exports.EntityManager = EntityManager;
