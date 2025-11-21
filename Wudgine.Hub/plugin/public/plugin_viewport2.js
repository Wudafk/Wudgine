import { defineComponent as v, ref as l, onMounted as y, resolveComponent as g, createElementBlock as n, openBlock as s, createElementVNode as u, createVNode as b, createCommentVNode as k, Fragment as A, renderList as C, toDisplayString as _, createTextVNode as x, createApp as w } from "vue";
const E = { class: "inspector-plugin" }, N = { key: 0 }, O = { key: 1 }, S = ["onClick"], I = { key: 2 }, j = /* @__PURE__ */ v({
  __name: "app",
  setup(i) {
    const e = window.editorAPI, t = l([]), o = l(null), p = l(!0);
    y(async () => {
      if (!e) {
        console.error("Editor API not found!");
        return;
      }
      const r = await e.getSceneState();
      t.value = r.objects, p.value = !1;
    });
    async function h(r) {
      o.value = await e.selectObject(r);
    }
    return (r, a) => {
      const f = g("UButton");
      return s(), n("div", E, [
        a[1] || (a[1] = u("h3", null, "Object Inspector", -1)),
        b(f),
        p.value ? (s(), n("div", N, "Loading scene...")) : (s(), n("ul", O, [
          (s(!0), n(A, null, C(t.value, (d) => (s(), n("li", {
            key: d.id,
            onClick: (M) => h(d.id)
          }, _(d.name), 9, S))), 128))
        ])),
        o.value ? (s(), n("p", I, [
          a[0] || (a[0] = x("Selected: ", -1)),
          u("strong", null, _(o.value.name), 1)
        ])) : k("", !0)
      ]);
    };
  }
}), B = ".inspector-plugin[data-v-1ee30db3]{font-family:sans-serif;padding:1rem;background-color:#2d2d2d;color:#fff;border-radius:8px}ul[data-v-1ee30db3]{list-style:none;padding:0}li[data-v-1ee30db3]{padding:8px;cursor:pointer;border-bottom:1px solid #444}li[data-v-1ee30db3]:hover{background-color:#555}", V = (i, e) => {
  const t = i.__vccOpts || i;
  for (const [o, p] of e)
    t[o] = p;
  return t;
}, c = /* @__PURE__ */ V(j, [["styles", [B]], ["__scopeId", "data-v-1ee30db3"]]), m = "plugin-viewport";
class L extends HTMLElement {
  _app = null;
  _props = {};
  // Определяем свойства для получения данных от Хоста
  set editorApi(e) {
    this._props.editorApi = e;
  }
  set pinia(e) {
    this._props.pinia = e;
  }
  set router(e) {
    this._props.router = e;
  }
  // Метод, вызываемый при добавлении элемента на страницу
  connectedCallback() {
    const e = this.attachShadow({ mode: "open" });
    if (c.styles && Array.isArray(c.styles)) {
      const o = document.createElement("style");
      o.textContent = c.styles.join(`
`), e.appendChild(o), console.log("✅ Стили плагина успешно внедрены в Shadow DOM.");
    }
    const t = document.createElement("div");
    e.appendChild(t), this._app = w(c), this._props.pinia && this._app.use(this._props.pinia), this._props.router && this._app.use(this._props.router), this._props.editorApi && this._app.provide("editorApi", this._props.editorApi), this._app.mount(t);
  }
  // Метод очистки при удалении элемента
  disconnectedCallback() {
    this._app && this._app.unmount();
  }
}
customElements.get(m) || customElements.define(m, L);
const D = () => {
};
export {
  D as default
};
