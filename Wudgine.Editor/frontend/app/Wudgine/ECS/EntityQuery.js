"use strict";
var __spreadArray = (this && this.__spreadArray) || function (to, from, pack) {
    if (pack || arguments.length === 2) for (var i = 0, l = from.length, ar; i < l; i++) {
        if (ar || !(i in from)) {
            if (!ar) ar = Array.prototype.slice.call(from, 0, i);
            ar[i] = from[i];
        }
    }
    return to.concat(ar || Array.prototype.slice.call(from));
};
Object.defineProperty(exports, "__esModule", { value: true });
exports.EntityQuery = void 0;
var EntityView_1 = require("./EntityView");
var EntityQuery = /** @class */ (function () {
    function EntityQuery(entityManager) {
        this.m_with = [];
        this.m_without = [];
        this.m_any = [];
        // An internal array to hold the query results.
        this.m_results = [];
        // The number of entities that match the query
        this.count = 0;
        this.m_entityManager = entityManager;
    }
    EntityQuery.prototype.With = function () {
        var _a;
        var components = [];
        for (var _i = 0; _i < arguments.length; _i++) {
            components[_i] = arguments[_i];
        }
        (_a = this.m_with).push.apply(_a, components);
        return this;
    };
    EntityQuery.prototype.Without = function () {
        var _a;
        var components = [];
        for (var _i = 0; _i < arguments.length; _i++) {
            components[_i] = arguments[_i];
        }
        (_a = this.m_without).push.apply(_a, components);
        return this;
    };
    EntityQuery.prototype.Any = function () {
        var _a;
        var components = [];
        for (var _i = 0; _i < arguments.length; _i++) {
            components[_i] = arguments[_i];
        }
        (_a = this.m_any).push.apply(_a, components);
        return this;
    };
    /**
     * @brief Выполняет запрос и возвращает объект EntityView.
     */
    EntityQuery.prototype.Build = function () {
        this._ResolveResults(true);
        // Возвращаем новый экземпляр EntityView с результатами
        return new EntityView_1.EntityView(this.m_results);
    };
    EntityQuery.prototype._ResolveResults = function (rebuild) {
        var _this = this;
        if (rebuild === void 0) { rebuild = false; }
        if (this.m_results && !rebuild)
            return;
        var allEntities = this.m_entityManager.getAllEntities();
        var results = [];
        var _loop_1 = function (entity) {
            var hasWith = this_1.m_with.every(function (compType) { return _this.m_entityManager.hasComponent(entity, compType); });
            var hasWithout = this_1.m_without.some(function (compType) { return _this.m_entityManager.hasComponent(entity, compType); });
            var hasAny = this_1.m_any.length > 0 ? this_1.m_any.some(function (compType) { return _this.m_entityManager.hasComponent(entity, compType); }) : true;
            if (hasWith && !hasWithout && hasAny) {
                var components = this_1.m_with.map(function (compType) { return _this.m_entityManager.getComponent(entity, compType); });
                results.push({ entityId: entity.id, components: components });
            }
        };
        var this_1 = this;
        for (var _i = 0, allEntities_1 = allEntities; _i < allEntities_1.length; _i++) {
            var entity = allEntities_1[_i];
            _loop_1(entity);
        }
        this.count = results.length;
    };
    /**
     * Iterates over the results of the query.
     */
    EntityQuery.prototype.Each = function (callback) {
        this._ResolveResults(true);
        for (var _i = 0, _a = this.m_results; _i < _a.length; _i++) {
            var result = _a[_i];
            callback.apply(void 0, __spreadArray([result.entity], result.components, false));
        }
    };
    return EntityQuery;
}());
exports.EntityQuery = EntityQuery;
