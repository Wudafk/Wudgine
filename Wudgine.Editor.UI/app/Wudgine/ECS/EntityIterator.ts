import { getComponentProxy, getContiguousBuffers, getComponentMetadata }
    from "Wudgine/ECS/ComponentMetadataModule.ts";
import type {EntityQueryFilter} from "Wudgine/ECS/EntityQuery.ts";
import type {ComponentClass} from "Wudgine/ECS/api/iComponentData.ts";

function getTypeSize(type: string): number {
    switch (type) {
        case "Float32": return 4;
        case "Float64": return 8;
        case "Int32": return 4;
        case "Int16": return 2;
        case "Int8": return 1;
        case "Uint32": return 4;
        case "Uint16": return 2;
        case "Uint8": return 1;
        case "Bool": return 1;
        default:
            throw new Error(`Unknown type size for: ${type}`);
    }
}

function computeComponentSize(metadata: { fields: { offset: number, type: string }[] }): number {
    if (!metadata.fields || metadata.fields.length === 0) return 0;

    // Найдём максимальный offset + размер поля
    let maxOffset = 0;

    for (const field of metadata.fields) {
        const typeSize = getTypeSize(field.type);
        const endOffset = field.offset + typeSize;
        if (endOffset > maxOffset) {
            maxOffset = endOffset;
        }
    }

    return maxOffset;
}

export class EntityIterator {
    private m_allEntityIds: number[];
    private m_componentData: any[];
    private m_index: number = 0;

    // The reusable component proxies and entity instance.
    private m_currentEntity: any;
    private m_proxies: any[] = [];

    constructor(allEntityIds: number[], componentData: any[]) {
        this.m_allEntityIds = allEntityIds;//TODO: остановился тут! allEntityIds == undefined! исправить!
        this.m_componentData = componentData;

        for (const comp of componentData) {
            const metadata = getComponentMetadata()[comp.name];
            if (!metadata) {
                // console.error(`No metadata found for component ${comp.name}`);
                console.log(`[Error]: No metadata found for component ${comp.name}`);
                continue;
            }

            const compSize = computeComponentSize(metadata);

            const proxy = getComponentProxy(comp.name, comp.dataView, -1, compSize);

            this.m_proxies.push(proxy);
        }

    }

    public hasNext(): boolean {
        return this.m_index < this.count();
    }

    public count(): number {
        return this.m_allEntityIds.length;
    }

    public next(): boolean {
        if (!this.hasNext()) {
            this.m_currentEntity = undefined;
            return false;
        }

        const currentId = this.m_allEntityIds[this.m_index];
        this.m_currentEntity = currentId;

        // The single "pointer-shifting" operation
        for (let j = 0; j < this.m_componentData.length; j++) {
            const comp = this.m_componentData[j]!;
            const compSize = getComponentMetadata()[comp.name]!.size; // Get the size

            // console.log("new check comp = ", comp)
            this.m_proxies[j]._updateOffset(comp.dataView, this.m_index, compSize);
        }

        this.m_index++;
        return true;
    }

    get index(): any {
        return this.m_index;
    }

    get entity(): any {
        return this.m_currentEntity;
    }

    get components(): any[] {
        return this.m_proxies;
    }
}

export function getEntityIterator(entityQueryFilter: EntityQueryFilter): EntityIterator {
    const buffers = getContiguousBuffers(entityQueryFilter);
    const allEntityIds = buffers["entities"];

    const componentData = entityQueryFilter.With!.map((componentType: ComponentClass) => {
        const componentTypeName = componentType.id;

        const dataView = buffers.dataViews[componentTypeName];

        const metadata = getComponentMetadata()[componentTypeName];

        if (!metadata) {
            console.error(`Metadata for component ${componentTypeName} not found.`);
            console.error(`Metadata = ${JSON.stringify(getComponentMetadata())}`);
            return { name: componentTypeName, offsets: [], dataView: null };
        }

        const offsets = metadata.fields.map(field => field.offset);

        return {name: componentTypeName, offsets, dataView};
    });

    return new EntityIterator(allEntityIds, componentData);
}