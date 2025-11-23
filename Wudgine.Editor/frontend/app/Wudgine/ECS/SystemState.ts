import {SystemManager} from "Wudgine/ECS/SystemManager.ts";
import {EntityManager} from "Wudgine/ECS/EntityManager.ts";

export class SystemState {
    constructor(public readonly systemManager: SystemManager,
                public readonly entityManager: EntityManager) {

    }
}