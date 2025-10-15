import {Engine} from "Wudgine/Engine/Engine.ts";
import {World} from "Wudgine/ECS/World.ts";
import {WorldManager} from "Wudgine/ECS/WorldManager.ts";
import {GameLoopSystem} from "Wudgine/ECS/systems/GameLoopSystem.ts";

export class WudgineRuntime {

    // @ts-ignore
    private m_engine: Engine = undefined;
    // @ts-ignore
    private m_world: World = undefined;
    // @ts-ignore
    private m_gameLoopSystem: GameLoopSystem = undefined;

    getEngine(): Engine {
        return this.m_engine;
    }

    getWorld(): World {
        return this.m_world;
    }

    getGameLoopSystem(): GameLoopSystem {
        return this.m_gameLoopSystem;
    }

    constructor() {

    }

    Init() {
        this.m_engine = new Engine();
        this.m_engine.Initialize();

        const worldManager: WorldManager = this.m_engine.getWorldManager();
        const worldId = worldManager.createWorld();

        // this.m_engine.SetupLikeSingleWorld(worldId);

        this.m_world = worldManager.getWorld(worldId);
    }

    Run(onUpdate: ((arg: number) => void)) {
        this.m_gameLoopSystem = new GameLoopSystem(this.m_world);
        this.m_gameLoopSystem.Run(onUpdate);
    }
}