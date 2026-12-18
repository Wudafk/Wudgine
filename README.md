# Wudgine — Modular C++17/20 3D Engine & Editor Ecosystem

Авторский кроссплатформенный 3D-движок и инструментальная экосистема на **C++17/20** (~42 500 строк кода, 43 библиотеки, строгая **Onion Architecture**).

> **Примечание для ревьюеров:** репозиторий опубликован в ознакомительных целях как архитектурная витрина. Сборка всей экосистемы требует локального окружения и внешних зависимостей, поэтому для быстрой оценки работы рендера и UI-моста приложена видеодемонстрация ниже.

---

## Демонстрация работы (Vulkan Render + C++/TypeScript UI Bridge)

https://github.com/user-attachments/assets/27feb2a1-01cb-4b91-97b2-889f6bd6498b

---

## Архитектура и ключевые модули

Проект разделён на независимые слои с минимальной связанностью (Low Coupling / High Cohesion):

* **`Wudgine.SDK`** — ядро движка на чистом C++:
  * **Data-Oriented ECS:** аналог API Unity DOTS (`EntityQuery`, реактивные системы, отложенные буферы команд `EntityCommandBuffer`, системные группы и фильтры).
  * **Multithreaded Job System:** пул потоков по числу ядер CPU, граф зависимостей задач (`JobHandle`), параллельные циклы (`iJobParallelFor`) и защита от гонок данных на уровне доступа к памяти (`AccessTracker`).
  * **Vulkan Rendering Pipeline:** графический конвейер на базе Vulkan (`RenderGraph`, загрузка 3D-моделей `.gltf`, текстур и GLSL-шейдеров).
  * **DI Container & Diagnostics:** собственный контейнер внедрения зависимостей с автоматическим разрешением конструкторов и система трассировки стека вызовов без накладных расходов в Release-сборке.
* **`Wudgine.ProjectBuilder` & `Wudgine.PackageManager`** — кастомная система сборки и управления зависимостями на **CMake + Python + Bash** с выборочной компиляцией модулей и разрешением транзитивных зависимостей.
* **`Wudgine.Editor` & `Wudgine.Editor.Viewport.Plugin.UI`** — модульный редактор с плагинной архитектурой вьюпорта и интерфейсом на базе **Ultralight / TypeScript / Nuxt** с зеркальным C++ ↔ TS ECS API.
* **`Wudgine.Hub` & `Wudgine.ProjectGenerator`** — менеджер проектов и генератор шаблонов окружения.
* **`Wudgine.Samples/VulkanUISyncDemo/`** — исходный код тестового проекта, показанного на видео выше (вращение 3D-объектов в Vulkan с привязкой 2D-виджетов TypeScript UI).

---

## Технологический стек

* **Core & Engine:** C++17/20, Vulkan, GLSL, GLM, EnTT, Onion Architecture, Data-Oriented Design (ECS)
* **Build & Tooling:** CMake, Python, Bash, Ninja / Make
* **Editor & UI Bridge:** Ultralight, TypeScript, Nuxt, Vue, WebSockets
