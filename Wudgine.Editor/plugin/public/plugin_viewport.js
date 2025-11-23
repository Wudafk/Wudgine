import { defineComponent as i, ref as u, onMounted as k, resolveComponent as p, createElementBlock as c, openBlock as d, createElementVNode as C, createVNode as l, createTextVNode as a, unref as _, withCtx as f } from "vue";
const x = { class: "inspector-plugin" }, w = /* @__PURE__ */ i({
    __name: "lol2",
    setup(r) {
        const o = window.editorAPI, e = u([]);
        u(null);
        const t = u(!0);
        k(async () => {
            if (!o) {
                console.error("Editor API not found!");
                return;
            }
            const v = await o.getSceneState();
            e.value = v.objects, t.value = !1;
        });
        function s() {
            alert("Кнопка в плагине нажата!");
        }
        const B = p("UButton");
        return (v, n) => (d(), c("div", x, [
            n[1] || (n[1] = C("h4", null, "Плагин Viewport", -1)),
            n[2] || (n[2] = C("p", null, "Этот текст и кнопка должны быть видны и стилизованы.", -1)),
            l(_(B), {
                color: "primary",
                variant: "solid",
                onClick: s
            }, {
                default: f(() => [...n[0] || (n[0] = [
                    a(" Кнопка из плагина 1 ", -1)
                ])]),
                _: 1
            }),
            n[3] || (n[3] = a(" ===laaaaal ", -1))
        ]));
    }
}), m = (r, o) => {
    const e = r.__vccOpts || r;
    for (const [t, s] of o)
        e[t] = s;
    return e;
}, I = /* @__PURE__ */ m(w, [["__scopeId", "data-v-c8d3c663"]]), U = /* @__PURE__ */ i({
    __name: "TestComponent",
    setup(r) {
        const o = p("UButton");
        return (e, t) => (d(), c("div", null, [
            t[1] || (t[1] = a(" Test Component ", -1)),
            l(_(o), null, {
                default: f(() => [...t[0] || (t[0] = [
                    a("Test Button", -1)
                ])]),
                _: 1
            })
        ]));
    }
}), g = /* @__PURE__ */ m(U, [["__scopeId", "data-v-ce98badd"]]), T = { class: "plugin-container" }, y = /* @__PURE__ */ i({
    __name: "app",
    props: ["components"],
    setup(r) {
        const o = p("UButton");
        function e() {
            alert("Кнопка в плагине нажата!");
        }
        return (t, s) => (d(), c("div", T, [
            l(_(o), {
                id: "qwe",
                color: "primary",
                variant: "solid",
                onClick: e
            }, {
                default: f(() => [...s[0] || (s[0] = [
                    a(" Кнопка из плагина 33 ", -1)
                ])]),
                _: 1
            }),
            l(g),
            l(I)
        ]));
    }
}), V = /* @__PURE__ */ m(y, [["__scopeId", "data-v-95a2e1d0"]]);
export {
    V as default
};
