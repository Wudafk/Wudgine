import {World} from "Wudgine/ECS/World.ts";

export class GameLoopSystem {
    private m_onUpdate: ((arg: number) => void) = (deltaTime: number) => {
    };

    constructor(private readonly m_world: World) {
    }

    dispose() {
    }

    Run(onUpdate: ((arg: number) => void)): void {
        this.m_onUpdate = onUpdate;
    }

    Tick(deltaTime: number): void {
        window.Wudgine.log("GameLoopSystem::Tick: deltaTime = " + deltaTime);

        this.m_world.Update(deltaTime);
        if (this.m_onUpdate) {
            this.m_onUpdate(deltaTime);
        }
    }

    RequestQuit(): void {
    }

    toString() {
        return "GameLoopSystem(world["+1+"])"
    }
    toJSON() {
        return "{}";
    }
}