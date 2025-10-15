// // Your main application hot-reloading logic
// void ReloadModule(const std::string& path) {
//     // 1. Найти и вызвать UnregisterModule из старой библиотеки
//     void* oldModule = GET_LIB_HANDLE(path); // Функция, которая находит уже загруженную библиотеку
//     if (oldModule) {
//         Wudgine::ModuleUnregisterFunction unregisterFunc =
//             (Wudgine::ModuleUnregisterFunction)GET_FUNC_ADDR(oldModule, Wudgine::ModuleUnregisterFunctionName.c_str());
//         if (unregisterFunc) {
//             unregisterFunc();
//         }
//         // 2. Выгрузить старую библиотеку
//         // Здесь используется FreeLibrary или dlclose
//         FREE_LIB(oldModule);
//     }
//
//     // 3. Загрузить новую библиотеку
//     void* newModule = LOAD_LIB(path.c_str());
//     if (newModule) {
//         Wudgine::ModuleRegisterFunction registerFunc =
//             (Wudgine::ModuleRegisterFunction)GET_FUNC_ADDR(newModule, Wudgine::ModuleRegisterFunctionName.c_str());
//         if (registerFunc) {
//             // 4. Инициализировать новую библиотеку
//             registerFunc();
//         }
//     }
// }