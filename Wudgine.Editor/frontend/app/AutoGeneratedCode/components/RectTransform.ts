import {iComponentData} from "Wudgine/ECS/api/iComponentData.ts";

export class RectTransform extends iComponentData("ECS::RectTransform") {
    x: number = 0.0;
    y: number = 0.0;
    width: number = 0.0;
    height: number = 0.0;
}
