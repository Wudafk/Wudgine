<template>
  <UApp>
<!--    <NuxtPage/>-->
  </UApp>
  <div id="unit-bar-container" style="width: 300px; height: 300px;"></div>

  <div id="debug">[debug]: empty</div>
  <!--  <plugin-viewport/>-->
</template>

<script setup lang="ts">
// import("/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/assets/Wudgine.Workbench/app/public/plugin-webcomponent.js");

// import {World} from "Wudgine/ECS/World.ts";
import {SystemManager} from "Wudgine/ECS/SystemManager.ts";
import {UnitBarsSystem} from "Wudgine/UI/UnitBarsSystem.ts";
import {UnitBarsSystem2} from "Wudgine/UI/UnitBarsSystem2.ts";
import {WudgineShell} from "Wudgine/Shell/WudgineShell.ts";
import {usePluginStore} from "~/stores/usePluginStore.js";
import { useAppSettingsStore } from '~/stores/appSettings';


const appSettingsStore = useAppSettingsStore();

let wudgineShell: WudgineShell;

onMounted(() => {
  // Функция для получения значения CSS-переменной
  const getDprFactorFromCSS = () => {
    if (typeof window !== 'undefined') {
      const rootStyle = getComputedStyle(document.documentElement);
      // Получаем значение CSS-переменной --dpr-factor
      let factor = rootStyle.getPropertyValue('--dpr-factor').trim();
      console.log(`11 [DPR] Обнаружен DPR-фактор: ${factor}`);

      // Преобразуем в число, по умолчанию 1
      return parseFloat(factor) || 1;
    }
    return 1;
  };

  // Устанавливаем фактор масштабирования в Pinia store
  const factor = getDprFactorFromCSS();
  appSettingsStore.setDprFactor(factor);
  const mediaQuery = 'screen and (min-resolution: 2dppx), screen and (-webkit-min-device-pixel-ratio: 2)';

  console.log(`[DPR] Обнаружен DPR-фактор: ${factor}`);
  // Проверяем, соответствует ли браузер HiDPI условиям
  if (window.matchMedia(mediaQuery).matches) {
    // Условие выполнено (MacOS, Retina): устанавливаем 0.5
    appSettingsStore.setDprFactor(0.5);
    console.log(`[DPR] Обнаружен DPR-фактор: 0.5 (через matchMedia)`);
  } else {
    // Условие не выполнено: оставляем 1.0
    appSettingsStore.setDprFactor(1);
    console.log(`[DPR] Обнаружен DPR-фактор: 1.0 (стандарт)`);
  }



  console.log("1 App onMounted");
  // window.EditorHost.OpenPlugin('Viewport', "http://localhost:33001/_nuxt/plugins/plugin-entry.client.ts");
  // window.EditorHost.OpenPlugin('Viewport', "http://localhost:33001", {
  //   x: 0,
  //   y: 0,
  //   width: 500,
  //   height: 800,
  // });
  // // window.EditorHost.OpenPlugin('Viewport', "http://localhost:3000/_nuxt/public/plugin-webcomponent.js");
  // window.EditorHost.OpenPlugin('Viewport', "http://localhost:33001", {
  //   x: 500,
  //   y: 250,
  //   width: 500,
  //   height: 800,
  // });

  const workspaceStore = useWorkspaceStore();
  const myWorkspace = workspaceStore.addWorkspace({id: 'MyQWEEditLayout'});
  // myWorkspace.
  workspaceStore.addWindow('MyQWEEditLayout', {
    id: "Viewport"
  });
  workspaceStore.addWindow('MyQWEEditLayout', {
    id: "Viewport2"
  });

  wudgineShell = new WudgineShell();

  wudgineShell.Run();

  const systemManager: SystemManager = wudgineShell.world.getSystemManager();
  systemManager.AddSystem<UnitBarsSystem>(new UnitBarsSystem(), "UI:#:UnitBarsSystem");
  // systemManager.AddSystem<UnitBarsSystem2>(new UnitBarsSystem2(), "UI:#:UnitBarsSystem2");
})


onUnmounted(() => {
  // wudgineShell.
})

</script>

<style>
/* index.vue или global.css */

/* Это предотвратит срабатывание hover-эффекта на неактивных разделителях */
body.is-dragging-splitter .area-divider::before {
  transition: none !important; /* Убираем анимацию, чтобы не было мерцания */
}

body.is-dragging-splitter {
}

body.is-dragging-splitter * {
  pointer-events: none!important;
}


</style>