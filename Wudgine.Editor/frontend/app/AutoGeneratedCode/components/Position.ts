import {iComponentData} from "Wudgine/ECS/api/iComponentData.ts";

export class Position extends iComponentData("Gameplay::Position") {
    x: number = 0.0;
    y: number = 0.0;
    z: number = 0.0;
}
