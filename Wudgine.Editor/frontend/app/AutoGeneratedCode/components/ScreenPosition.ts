import {iComponentData} from "Wudgine/ECS/api/iComponentData.ts";

export class ScreenPosition extends iComponentData("Gameplay::ScreenPosition") {
    x: number = 0.0;
    y: number = 0.0;
}
