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
exports.EntityView = void 0;
var EntityView = /** @class */ (function () {
    /**
     * @brief Конструктор принимает результаты запроса от EntityQuery.
     */
    function EntityView(results) {
        this.m_results = results;
    }
    /**
     * @brief Итерирует по сущностям и их компонентам.
     * @param callback Функция, которая будет вызвана для каждой сущности.
     */
    EntityView.prototype.Each = function (callback) {
        for (var _i = 0, _a = this.m_results; _i < _a.length; _i++) {
            var result = _a[_i];
            callback.apply(void 0, __spreadArray([result.entity], result.components, false));
        }
    };
    return EntityView;
}());
exports.EntityView = EntityView;
