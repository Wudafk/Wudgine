import {type WorldId} from "Wudgine/ECS/types/WorldId.ts";
import {World} from "Wudgine/ECS/World.ts";

export class WorldManager {
    private m_world: World = new World();
    createWorld(): WorldId {
        return 1;
    }
    getWorld(worldId: WorldId): World {
        if (!this.m_world) {
            this.m_world = new World();
        }
        return this.m_world;
    }
}