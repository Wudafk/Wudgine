// // plugins/ecs.client.ts
//
// // Импортируйте ваш ECS-движок и системы
// import { WudgineRuntime } from 'Wudgine/Runtime/WudgineRuntime.ts';
// import { World } from 'Wudgine/ECS/World.ts';
// import { Engine } from 'Wudgine/Engine/Engine.ts';
// import { SystemManager } from 'Wudgine/ECS/SystemManager.ts';
// import { UnitBarsSystem } from 'Wudgine/UI/UnitBarsSystem.ts';
//
// // import { RenderSystem } from '~/ecs/systems/RenderSystem';
// // import { MovementSystem } from '~/ecs/systems/MovementSystem';
//
// export default defineNuxtPlugin((nuxtApp) => {
//     console.log('ECS World is being initialized on the client-side.');
//
//     // Создаем ECS-мир
//     // const wudgineRuntime: WudgineRuntime = new WudgineRuntime();
//     //
//     // wudgineRuntime.Init();
//     //
//     // let fullTime: number = 0;
//     // wudgineRuntime.Run((deltaTime: number) => {
//     //     console.log("wudgineRuntime tick deltaTime = ", deltaTime)
//     //     const debug = window.document.getElementById("debug");
//     //     if (!debug) return;
//     //     debug.innerHTML = "[debug]: 2 UpdateUI (inside) = " + fullTime;
//     // });
//     // window.wudgine = window.wudgine || {};
//     // window.wudgine.Runtime = wudgineRuntime;
//     //
//     // const gameLoopSystem = window.wudgine.Runtime.getGameLoopSystem();
//     //
//     // //@ts-ignore
//     // window.UpdateUI = function UpdateUI(deltaTime: number) {
//     //     // console.log("window.UpdateUI tick deltaTime = ", deltaTime)
//     //
//     //     const debug = window.document.getElementById("debug");
//     //     // console.log("window.UpdateUI tick debug = ", debug)
//     //
//     //     if (!debug) return;
//     //     fullTime+= deltaTime;
//     //     // debug.innerHTML = "[debug]: 1 UpdateUI = " + JSON.stringify(gameLoopSystem);
//     //     // console.log("window.UpdateUI tick gameLoopSystem = ", gameLoopSystem)
//     //
//     //     gameLoopSystem.Tick(deltaTime);
//     // }
//     //
//     // EnableMock();
//     // InitModule();
//
//     // Регистрируем все ваши системы
//     // ecsWorld.addSystem(new MovementSystem());
//     // ecsWorld.addSystem(new RenderSystem());
//
//     // TODO: Добавьте здесь начальные сущности
//
//     // Предоставляем экземпляр ECS-мира всему Nuxt-приложению
//     // Теперь он будет доступен в любом компоненте как `nuxtApp.$ecsWorld`
//     // или `this.$ecsWorld`
//     return {
//         provide: {
//             // wudgineRuntime: wudgineRuntime,//wudgineRuntime
//         }
//     };
// });