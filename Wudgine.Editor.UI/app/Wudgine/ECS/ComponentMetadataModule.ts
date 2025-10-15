import {type EntityQueryFilter} from "Wudgine/ECS/EntityQuery.ts";
import {
    componentMetadataMock,
    componentMetadataToString,
    getContiguousBuffersMock
} from "Wudgine/ECS/mock/mockComponentMetadata.ts";

const componentPrototypes = new Map();
const componentInstances = new Map();

export class ComponentMetadataModule {
    public InitModule() {
        componentPrototypes.clear();
        componentInstances.clear();
        const componentMetadata = getComponentMetadata();
        console.log(`ww componentMetadata = ` + JSON.stringify(componentMetadata));

        for (const componentName in componentMetadata) {
            const meta: ComponentMeta = componentMetadata[componentName]!;

            const prototype = Object.create(null);

            Object.defineProperty(prototype, '_updateOffset', {
                value(dataView: any, index: number, componentSize: number) {
                    // console.log("_updateOffset = index = " + index + "; componentSize = " + componentSize)
                    this._dataView = dataView;
                    this._offset = index * componentSize;
                },
                configurable: true
            });
            Object.defineProperty(prototype, 'toString', {
                value() {
                    const toString = componentMetadataToString[componentName];
                    if (toString) {
                        return toString(this);
                    }
                    throw new Error(`No toString method on this object = ${this}`);
                },
                configurable: true
            });

            // console.log(`-9 ww translate componentMetadataToString meta.fields = ` + meta.fields);

            for (const field_ of meta.fields) {
                let field = field_;
                const getMethod = `get${field.type}`;
                const setMethod = `set${field.type}`;
                // console.log(`-9 ww translate componentMetadataToString getMethod = ` + getMethod);
                // console.log(`-9 ww translate componentMetadataToString field.name = ` + field.name);

                Object.defineProperty(prototype, field.name, {
                    get() {

                        if (this._offset < 0) {
                            throw new Error("Cannot read component data. The iterator is not pointing to a valid entity. Ensure that 'entityIterator.next()' has been called at least once before attempting to access component data.");
                        }

                        if (this._dataView === null) {
                            throw new Error("Attempted to access component data on an uninitialized or invalid proxy object. The _offset is negative, indicating a logic error in the EntityIterator or SystemManager.");
                        }

                        const dataView: DataView = this._dataView;

                        
                        if (dataView instanceof DataView) {

                            if (getMethod == "getFloat32") {

                                const getter = this._dataView["getFloat32"];
                                if (getter) {

                                    const res = getter.call(this._dataView, this._offset + field.offset, true);
                                    // console.log("getters = getter = res = " + res + "; this._offset = " + this._offset + "; field.offset = " + field.offset + "; field.name = " + field.name)

                                    return res;
                                }
                            }
                        }
                        return null;
                    },
                    set(value) {
                        this._dataView[setMethod](this._offset + field.offset, value, true);
                    },
                    configurable: true
                });
            }

            // console.log(`-9 ww translate componentMetadataToString componentName = ` + componentName);

            componentPrototypes.set(componentName, prototype);
            componentInstances.set(componentName, Object.create(prototype));
        }
    }
}

export function getComponentProxy(componentName: string, dataView: any, index: number, componentSize: number) {
    // console.log(`6 -19 ww translate componentMetadataToString `);

    const instance = componentInstances.get(componentName);
    // console.log(`7 -19 ww translate componentMetadataToString `);

    // console.log(`-19 ww translate componentMetadataToString componentName = ` + componentName + "; instance = " + instance);

    instance._updateOffset(dataView, index, componentSize);
    // console.log(`8 -19 ww translate componentMetadataToString `);

    // const float32Array = new Float32Array(dataView.buffer);
    // for (let i = 0; i < float32Array.length; i++) {
    //     console.log(`float32Array[${i}] = ${float32Array[i]}`);
    // }

    // const float32Array = new Float32Array(dataView.buffer);
    // if (float32Array) {
    //     let hexString = '';
    //     for (let i = 0; i < float32Array.length; i++) {
    //         const byte = float32Array!.at(i)!.toString(16).padStart(2, '0');
    //         hexString += byte + ' ';
    //     }
    //     console.log("za JS raw bytes:" + hexString + "; float32Array.length = " + float32Array.length);
    // }

    return instance;
}

/**
 * Преобразует объект EntityQueryFilter в массив имен компонентов.
 * @param {EntityQueryFilter} entityQueryFilter
 * @returns {string[]}
 */
function getContiguousBuffersComponentNamesArrayData(entityQueryFilter: EntityQueryFilter) {
    const componentNames: string[] = [];

    // Проверяем каждое свойство фильтра
    if (entityQueryFilter.With) {
        entityQueryFilter.With.forEach(component => componentNames.push(component.id));
    }
    if (entityQueryFilter.Without) {
        entityQueryFilter.Without.forEach(component => componentNames.push(component.id));
    }
    if (entityQueryFilter.Any) {
        entityQueryFilter.Any.forEach(component => componentNames.push(component.id));
    }
    if (entityQueryFilter.Shared) {
        entityQueryFilter.Shared.forEach(component => componentNames.push(component.id));
    }
    window.Wudgine.log("componentNames = " + JSON.stringify(componentNames));
    return componentNames;
}

function getJsProperty(obj, key) {
    if (obj && typeof obj.get === 'function') {
        return obj.get(key);
    }
    return undefined;
}

export function getContiguousBuffersCpp(entityQueryFilter: EntityQueryFilter) {
    const componentNames = getContiguousBuffersComponentNamesArrayData(entityQueryFilter);

    // Call the C++ function with the component names.
    // Assuming 'window.Wudgine.getContiguousBuffers' is correctly bound.
    const cppData = window.WudgineBridge!.getContiguousBuffers(componentNames);

    // const result = Object.assign({}, cppData);
    const {entities, ...buffers} = cppData;
    // // The result from C++ is: { entities: [...], ComponentName: ArrayBuffer }
    const result: {
        entities: string[];
        buffers: { [key: string]: ArrayBuffer };
        dataViews: { [key: string]: DataView };
    } = {
        entities: cppData.entities,
        buffers: {},
        dataViews: {},
    };

    // Iterate through the requested components to populate the result object.
    for (const name of componentNames) {
        if (buffers[name]) {
            // const nativeObject = Object.assign({}, { buffer: cppData[name] });
            // const componentBuffer = nativeObject.buffer;
            // const jsValue = componentBuffer;
            // const jsValue = buffers[name];
            //@ts-ignore
            const nativeBuffer: ArrayBuffer = cppData[name];//window.WudgineBridge.getNativeArrayBuffer(cppData[name]);
            // (new DataView(ArrayBuffer)).getFloat64()
            // const u8 = new Uint8Array(nativeBuffer);
            // if (u8 !== undefined && u8.at(0) !== undefined) {
            //     console.log("Raw bytes for " + name +'; nativeBuffer.byteLength = ' + nativeBuffer.byteLength + ":", u8.at(0));
            // }

            // Check if the JSValue is a valid ArrayBuffer
            if (nativeBuffer && nativeBuffer.byteLength !== undefined) {
                // window.Wudgine.log("3-2-2-1-1-2 getContiguousBuffersCpp = " + JSON.stringify(componentNames) + "; jsValue = " + jsValue + "; result = " + JSON.stringify(result.entities));

                // You can now safely create a DataView from it
                result.buffers[name] = nativeBuffer;
                // const temp = Object.assign({}, { buffer: jsValue });
                // const nativeBuffer = temp.buffer;

// Now, `nativeBuffer` is a true ArrayBuffer.
                const dataView = new DataView(nativeBuffer);
                // const dataView = new DataView(jsValue);
                result.dataViews[name] = dataView;
            }
            // result.buffers[name] = cppData[name];

            // Create a DataView for direct access to the buffer.
            // result.dataViews[name] = new DataView(cppData[name]);
            // window.Wudgine.log("3-2-3 getContiguousBuffersCpp = " + JSON.stringify(componentNames));

        }
    }
    return result;
}

export function getContiguousBuffers(entityQueryFilter: EntityQueryFilter) {
    const isMock = !window.Wudgine.isRunningInWudgineEngine();
    if (isMock) {
        return getContiguousBuffersMock(entityQueryFilter);
    } else {
        return getContiguousBuffersCpp(entityQueryFilter);

        // const res = window.WudgineBridge!.getContiguousBuffers(getContiguousBuffersComponentNamesArrayData(entityQueryFilter));
        //
        // function bufferToString(buffer: ArrayBuffer) {
        //     // Create a Uint8Array view of the buffer
        //     const view = new Uint8Array(buffer);
        //
        //     // Use TextDecoder to convert the bytes to a string
        //     const decoder = new TextDecoder('utf-8');
        //     return decoder.decode(view);
        // }
        //
        // window.Wudgine.log("1 getContiguousBuffers ");
        // window.Wudgine.log("1 getContiguousBuffers = " + res["Gameplay::Position"]);
        // window.Wudgine.log("2 getContiguousBuffers res = " + bufferToString(res["Gameplay::Position"]));
        // return res;
    }
}


export function getComponentMetadata() {
    const isMock = !window.Wudgine.isRunningInWudgineEngine();
    if (isMock) {
        return componentMetadataMock;
    } else {
        return window.WudgineBridge!.componentMetadata;
    }
}
