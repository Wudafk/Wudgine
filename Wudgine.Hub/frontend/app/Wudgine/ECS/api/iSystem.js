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
exports.TestSystem = exports.f = exports.iSystem = exports.BaseSystem = exports.iTypedBaseSystem = exports.iBaseSystem = void 0;
var iComponentData_ts_1 = require("./iComponentData.ts");
var EntityQuery_ts_1 = require("Wudgine/ECS/EntityQuery.ts");
var Position = /** @class */ (function (_super) {
    __extends(Position, _super);
    function Position() {
        var _this = _super !== null && _super.apply(this, arguments) || this;
        _this.id = "Position";
        return _this;
    }
    return Position;
}(iComponentData_ts_1.iComponentData));
var Velocity = /** @class */ (function (_super) {
    __extends(Velocity, _super);
    function Velocity() {
        var _this = _super !== null && _super.apply(this, arguments) || this;
        _this.id = "Velocity";
        return _this;
    }
    return Velocity;
}(iComponentData_ts_1.iComponentData));
var Scale = /** @class */ (function (_super) {
    __extends(Scale, _super);
    function Scale() {
        var _this = _super !== null && _super.apply(this, arguments) || this;
        _this.id = "Scale";
        return _this;
    }
    return Scale;
}(iComponentData_ts_1.iComponentData));
var Scale2 = /** @class */ (function (_super) {
    __extends(Scale2, _super);
    function Scale2() {
        var _this = _super !== null && _super.apply(this, arguments) || this;
        _this.id = "Scale2";
        return _this;
    }
    return Scale2;
}(iComponentData_ts_1.iComponentData));
var Parent = /** @class */ (function (_super) {
    __extends(Parent, _super);
    function Parent() {
        var _this = _super !== null && _super.apply(this, arguments) || this;
        _this.id = "Parent";
        return _this;
    }
    return Parent;
}(iComponentData_ts_1.iComponentData));
var iBaseSystem = /** @class */ (function () {
    function iBaseSystem(m_queryFilter) {
        this.m_queryFilter = m_queryFilter;
        //@ts-ignore
        this._dataView = null;
    }
    iBaseSystem.prototype.OnCreate_Internal = function (systemState) {
        // Здесь мы создаем EntityQuery на основе компонентов из конфигурации.
        var query = new EntityQuery_ts_1.EntityQuery(systemState.entityManager);
        if (this.m_queryFilter.With && this.m_queryFilter.With.length > 0) {
            query.With.apply(query, this.m_queryFilter.With);
        }
        if (this.m_queryFilter.Without && this.m_queryFilter.Without.length > 0) {
            query.Without.apply(query, this.m_queryFilter.Without);
        }
        if (this.m_queryFilter.Any && this.m_queryFilter.Any.length > 0) {
            query.Any.apply(query, this.m_queryFilter.Any);
        }
        this._dataView = query.Build();
    };
    iBaseSystem.prototype.OnCreate = function (systemState) {
        this.OnCreate_Internal(systemState);
    };
    iBaseSystem.prototype.OnDestroy = function (systemState) {
    };
    return iBaseSystem;
}());
exports.iBaseSystem = iBaseSystem;
var iTypedBaseSystem = /** @class */ (function (_super) {
    __extends(iTypedBaseSystem, _super);
    function iTypedBaseSystem(p_dependencies) {
        var _this = _super.call(this, p_dependencies.filter) || this;
        _this.p_dependencies = p_dependencies;
        return _this;
    }
    return iTypedBaseSystem;
}(iBaseSystem));
exports.iTypedBaseSystem = iTypedBaseSystem;
var BaseSystem = /** @class */ (function (_super) {
    __extends(BaseSystem, _super);
    function BaseSystem(dependencies) {
        return _super.call(this, dependencies) || this;
    }
    return BaseSystem;
}(iTypedBaseSystem));
exports.BaseSystem = BaseSystem;
// ✅ Фабричная функция, которая создает класс системы.
function iSystem(dependencies) {
    // Эта функция возвращает класс, который вы будете наследовать
    var GeneratedSystem = /** @class */ (function (_super) {
        __extends(GeneratedSystem, _super);
        function GeneratedSystem() {
            var _a;
            // Передаем фильтр в конструктор родителя
            var _this = _super.call(this, ((_a = dependencies.filter) !== null && _a !== void 0 ? _a : {})) || this;
            _this.dependencies = dependencies;
            return _this;
        }
        return GeneratedSystem;
    }(BaseSystem));
    return GeneratedSystem;
}
exports.iSystem = iSystem;
function f() {
    var components = [];
    for (var _i = 0; _i < arguments.length; _i++) {
        components[_i] = arguments[_i];
    }
    return components;
}
exports.f = f;
var TestSystem = /** @class */ (function (_super) {
    __extends(TestSystem, _super);
    function TestSystem() {
        return _super.call(this) || this;
    }
    TestSystem.prototype.Update = function (deltaTime, entity, pos, parentOrScale) {
    };
    return TestSystem;
}(iSystem({
    scheduling: {
    // UpdateInGroup: typeof DrawWebSystemGroup;
    // UpdateAfter: [typeof Gqwe, typeof Gqwe2];
    // UpdateBefore: [typeof Gqwe, typeof Gqwe2];
    },
    reactiveFilter: {
        Changed: [Position],
    },
    filter: {
        With: f(Position),
        Without: [],
        Any: f(Parent, Scale),
        // Shared: [typeof SharedUnitComponent];
    },
    Frequency: 30,
})));
exports.TestSystem = TestSystem;
var MyFullSystem3 = /** @class */ (function (_super) {
    __extends(MyFullSystem3, _super);
    function MyFullSystem3() {
        return _super !== null && _super.apply(this, arguments) || this;
    }
    MyFullSystem3.prototype.Update = function (deltaTime, entity, vel, pos, pos2) {
        // pos.x += vel.x * deltaTime;
        // pos.y += vel.y * deltaTime;
    };
    return MyFullSystem3;
}(iSystem({
    filter: {
        With: f(Parent, Position),
        Without: f(),
        Any: f(Parent, Position),
    },
})));
