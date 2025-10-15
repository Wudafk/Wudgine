// TypeScript интерфейс
interface PluginHost {
    loadAsset: (assetName: string) => void;
    requestClose: () => void;
}

// Этот файл содержит логику для АВТОНОМНОГО Dev Mode (когда плагин запущен один).
// В Prod-режиме (когда он загружен хостом), Rollup ИГНОРИРУЕТ этот файл
// и вместо него использует глобальный window.PluginHostAPI.usePluginHost.

export function usePluginHost(pluginId: string): PluginHost {

    // Реализация для СТАНДАРТНОГО DEV MODE (запущен nuxi dev отдельно)
    // Здесь нет ни хоста, ни C++, поэтому логика должна быть мокнутой.
    console.warn(`[DEV MODE]: Using standalone implementation for ${pluginId}. Communication is mocked.`);

    return {
        loadAsset: (assetName: string) => {
            console.log(`[DEV STANDALONE]: Mock loading asset ${assetName}`);
        },
        requestClose: () => {
            console.log(`[DEV STANDALONE]: Mock closing plugin.`);
        },
    };
}