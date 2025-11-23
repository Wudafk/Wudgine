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
var iSystem_1 = require("../../ECSDataProxy/include/api/iSystem");
var Position_1 = require("../../ECSDataProxy/include/components/Position");
// The HTML element where all the unit bars will be rendered
var BAR_CONTAINER_ID = 'unit-bar-container';
var UnitBarsSystem = /** @class */ (function (_super) {
    __extends(UnitBarsSystem, _super);
    function UnitBarsSystem() {
        var _this = _super !== null && _super.apply(this, arguments) || this;
        // A map to keep track of the HTML elements for each entity.
        // The key is the entity ID, the value is the HTMLElement.
        // @ts-ignore
        _this.bars = new Map();
        _this.container = null;
        return _this;
    }
    UnitBarsSystem.prototype.OnCreate = function (systemState) {
        console.log("UnitBarsSystem: Initializing...");
        // Get the container element once, during creation.
        this.container = document.getElementById(BAR_CONTAINER_ID);
        if (!this.container) {
            console.error("Unit bar container with ID '".concat(BAR_CONTAINER_ID, "' not found."));
        }
        // this._query = new EntityQuery(systemState.entityManager)
        //     .With(Position)
        //     .Build();
    };
    UnitBarsSystem.prototype.OnDestroy = function (systemState) {
        console.log("UnitBarsSystem: Cleaning up...");
        // Remove all HTML elements to prevent memory leaks.
        if (this.container) {
            this.container.innerHTML = '';
        }
        this.bars.clear();
    };
    UnitBarsSystem.prototype.Update = function (deltaTime) {
        var _this = this;
        // Now you can call the Each() method directly on the query object.
        this._view.Each(function (entity, pos) {
            // Your update logic for each entity goes here.
            var bar = _this.bars.get(entity.id);
            if (!bar) {
                // ... create a new bar ...
            }
            // ... update bar position ...
        });
        // pos.x += vel.x * deltaTime;
        // pos.y += vel.y * deltaTime;
    };
    return UnitBarsSystem;
}((0, iSystem_1.iSystem)({
    components: [Position_1.Position]
})));
