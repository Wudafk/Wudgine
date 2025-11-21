import type {EntityQueryFilter} from "Wudgine/ECS/EntityQuery.ts";
import type {ComponentClass} from "Wudgine/ECS/api/iComponentData.ts";


export const componentMetadataToString: { [key: string]: (c:any) => string } = {
    "Gameplay::Position": (c: any) => {
        return `Position(${c.x},${c.y},${c.z})`;
    },
    "Gameplay::ScreenPosition": (c: any) => {
        return `ScreenPosition(${c.x},${c.y}})`;
    },
    "ECS::RectTransform": (c: any) => {
        return `RectTransform(${c.x},${c.y},${c.width},${c.height})`;
    }
};

export const componentMetadataMock: { [key: string]: ComponentMeta } = {
    "Gameplay::Position": {
        size: 12,
        fields: [
            {name: 'x', type: 'Float32', offset: 0},
            {name: 'y', type: 'Float32', offset: 4},
            {name: 'z', type: 'Float32', offset: 8}
        ]
    },
    "Gameplay::ScreenPosition": {
        size: 8,
        fields: [
            {name: 'x', type: 'Float32', offset: 0},
            {name: 'y', type: 'Float32', offset: 4}
        ]
    },
    // Health: {size: 4, fields: ['value']}
};

// Фиктивные данные, представленные как карта сущностей и их компонентов.
const mockRegistry: { [key: number]: any } = {
    101: {
        "Gameplay::Position": {x: 10.5, y: 20.2, z: -0.15},
        "Gameplay::ScreenPosition": {x: 10.5, y: 20.2, z: -0.15},
        // Health: {value: 100}
    },
    // 102: {
    //     Health: {value: 75}
    // },
    103: {
        "Gameplay::Position": {x: 55.0, y: -12.8, z: -0.39},
        "Gameplay::ScreenPosition": {x: 30.5, y: 20.2, z: -0.15},
        // Health: {value: 50}
    },
    104: {
        "Gameplay::Position": {x: 13.0, y: -12.8, z: -0.39},
        "Gameplay::ScreenPosition": {x: 40.5, y: 20.2, z: -0.15},
    }
};

// export function IsCPPConnected(): boolean {
//     if (!window.componentMetadata) return false;
//     return true;
// }

export function getContiguousBuffersMock(entityQueryFilter: EntityQueryFilter) {
    // 1. Фильтруем сущности, чтобы найти те, которые имеют ВСЕ запрошенные компоненты.
    const allEntityIds = Object.keys(mockRegistry).map(id => parseInt(id, 10));

    // 2. Фильтруем сущности, чтобы найти те, которые соответствуют ВСЕМ условиям.
    const filteredEntityIds = allEntityIds.filter(id => {
        const entityComponents = mockRegistry[id];
        if (!entityComponents) return false;

        // Фильтр 'with': сущность должна иметь все эти компоненты
        const hasAllWith = entityQueryFilter.With!.every((componentType: ComponentClass) => entityComponents[componentType.id]);
        if (!hasAllWith) return false;

        // Фильтр 'Exclude': сущность не должна иметь ни одного из этих компонентов
        const hasNoneExclude = entityQueryFilter.Exclude!.every((componentType: ComponentClass) => !entityComponents[componentType.id]);
        if (!hasNoneExclude) return false;

        // Фильтр 'any': если список не пуст, сущность должна иметь хотя бы один из этих компонентов
        if (entityQueryFilter.Any!.length > 0) {
            const hasAny = entityQueryFilter.Any!.some((componentType: ComponentClass) => entityComponents[componentType.id]);
            if (!hasAny) return false;
        }

        return true;
    });

    const mockBuffers: any = {
        entities: filteredEntityIds,
        dataViews: {}
    };

    // 3. Создаем буферы только для компонентов из списка 'with'
    const componentsToBuffer = entityQueryFilter.With!;

    for (const componentType of componentsToBuffer) {
        const componentTypeName = componentType.id;
        if (!componentMetadataMock[componentTypeName]) continue;

        const compSize = componentMetadataMock[componentTypeName].size;
        const totalSize = filteredEntityIds.length * compSize;

        const buffer = new ArrayBuffer(totalSize);
        const dataView = new DataView(buffer);
        // В этом случае, offsets не нужны, так как данные уже упакованы и смещение
        // можно вычислить как `index * compSize`. Но чтобы ваш `EntityIterator` работал,
        // мы их оставим как имитацию.
        const offsets: number[] = new Array(filteredEntityIds.length).fill(undefined);

        let byteOffset = 0;

        for (let i = 0; i < filteredEntityIds.length; i++) {
            const entityId: number = filteredEntityIds[i]!;
            const entityData = mockRegistry[entityId][componentTypeName];

            if (entityData) {
                // Записываем смещение
                offsets[i] = byteOffset;

                // Записываем данные компонента в буфер
                if (componentTypeName === 'ECS::RectTransform') {
                    dataView.setFloat32(byteOffset, entityData.x, true);
                    dataView.setFloat32(byteOffset + 4, entityData.y, true);
                    dataView.setFloat32(byteOffset + 8, entityData.width, true);
                    dataView.setFloat32(byteOffset + 12, entityData.height, true);
                } else if (componentTypeName === 'Gameplay::Position') {
                    dataView.setFloat32(byteOffset, entityData.x, true);
                    dataView.setFloat32(byteOffset + 4, entityData.y, true);
                    dataView.setFloat32(byteOffset + 8, entityData.z, true);
                }  else if (componentTypeName === 'Gameplay::ScreenPosition') {
                    dataView.setFloat32(byteOffset, entityData.x, true);
                    dataView.setFloat32(byteOffset + 4, entityData.y, true);
                } else if (componentTypeName === 'Health') {
                    dataView.setInt32(byteOffset, entityData.value, true);
                }
                byteOffset += compSize;
            }
        }

        mockBuffers.dataViews[componentTypeName] = new DataView(buffer);//{buffer: buffer};
        // mockBuffers['offsets_' + componentTypeName] = offsets;
    }

    return mockBuffers;
}
