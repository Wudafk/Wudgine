import {World} from "Wudgine/ECS/World.ts";
import {SystemManager} from "Wudgine/ECS/SystemManager.ts";
import {UnitBarsSystem} from "Wudgine/UI/UnitBarsSystem.ts";
import {WudgineRuntime} from "Wudgine/Runtime/WudgineRuntime.ts";
import {ComponentMetadataModule} from "Wudgine/ECS/ComponentMetadataModule.ts";


export class WudgineShell {
    public get world(): World {
        return this._world;
    };

    public get wudgineRuntime(): WudgineRuntime {
        return this._wudgineRuntime;
    };

    //@ts-ignore
    private _world: World;
    //@ts-ignore
    private _wudgineRuntime: WudgineRuntime;
    //@ts-ignore
    private _componentMetadataModule: ComponentMetadataModule;

    Run() {
        this._wudgineRuntime = new WudgineRuntime();
        const wudgineRuntime = this._wudgineRuntime;
        wudgineRuntime.Init();
        this._world = wudgineRuntime.getWorld();

        let fullTime: number = 0;
        wudgineRuntime.Run((deltaTime: number) => {
            // console.log("wudgineRuntime tick deltaTime = ", deltaTime)
            window.Wudgine.log("wudgineRuntime::Run update callback: deltaTime = " + deltaTime);
        });

        const gameLoopSystem = wudgineRuntime.getGameLoopSystem();

        let elapsedTime = 0.0;
        //@ts-ignore
        function UpdateUI(deltaTime: number) {
            // console.log("UpdateUI update time: " + deltaTime);
            // console.log("window.UpdateUI tick deltaTime = ", deltaTime)
            elapsedTime += deltaTime;
            const debug = window.document.getElementById("debug");
            // console.log("window.UpdateUI tick debug = ", debug)

            if (!debug) return;
            console.log("UpdateUI update time: " + deltaTime);

            fullTime += deltaTime;
            // window.Wudgine.log("UpdateUI: elapsedTime = " + elapsedTime);
            // console.log("window.UpdateUI tick gameLoopSystem = ", gameLoopSystem)

            gameLoopSystem.Tick(deltaTime);
        }
        window.Wudgine = window.Wudgine || {
            WudgineRuntime: wudgineRuntime,
            UpdateUI: UpdateUI,
            isRunningInWudgineEngine: () => {
                // return !!window.WudgineAPI;
                return !!window.WudgineBridge;
            },
            log: (message: string) => {
                const debug = window.document.getElementById("debug");
                if (!debug) return;
                debug.innerHTML = "[log]: " + message;
            },
        };

        this._componentMetadataModule = new ComponentMetadataModule();
        this._componentMetadataModule.InitModule();

        const isMock = !window.Wudgine.isRunningInWudgineEngine();
        console.log("check isMock = " + isMock);
        if (isMock) {
            setInterval(() => {
                window.Wudgine.UpdateUI(0);
            }, 0);

            const deltaTime: number = 10000;
            setInterval(() => {
                window.Wudgine.UpdateUI(deltaTime);
            }, deltaTime);
        } else {
            window.WudgineBridge!.onAppReady();
            console.log("check isMock = " + isMock + "; onAppReady = true!!");
        }
    }

}