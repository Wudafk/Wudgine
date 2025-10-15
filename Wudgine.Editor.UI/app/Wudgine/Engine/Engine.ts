import {WorldManager} from "Wudgine/ECS/WorldManager.ts";

export class Engine {

    //@ts-ignore
    private m_worldManager: WorldManager = undefined;

    constructor() {

    }

    Initialize() {
        this.m_worldManager = new WorldManager();
    }

    getWorldManager(): WorldManager {
        return this.m_worldManager;
    }
}