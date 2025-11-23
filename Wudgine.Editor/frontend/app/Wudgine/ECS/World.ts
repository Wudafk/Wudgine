import {type DeltaTime} from "Wudgine/ECS/types/DeltaTime.ts";
import {SystemManager} from "Wudgine/ECS/SystemManager.ts";
import {EntityManager} from "Wudgine/ECS/EntityManager.ts";

export class World {
    private m_systemManager: SystemManager;
    private m_entityManager: EntityManager;

    constructor() {
        this.m_entityManager = new EntityManager();
        this.m_systemManager = new SystemManager(this.m_entityManager);
    }

    Update(deltaTime: DeltaTime) {
        this.m_systemManager.Update(deltaTime);
    }

    getSystemManager() {
        return this.m_systemManager;
    }

    getEntityManager() {
        return this.m_entityManager;
    }
}