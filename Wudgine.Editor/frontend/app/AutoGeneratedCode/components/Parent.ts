import {Entity} from "Wudgine/ECS/Entity.ts";
import {iComponentData} from "Wudgine/ECS/api/iComponentData.ts";

export class Parent extends iComponentData("ECS::Parent") {
    //@ts-ignore
    parentEntity: Entity = null;
}
