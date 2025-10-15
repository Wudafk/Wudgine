#include "Wudgine.Asset.Mesh/Handler/MeshAssetHandler.hpp"
#include "Wudgine.Asset.Mesh/Types/MeshAsset.hpp"
#include "Wudgine.Asset/AssetUtility.hpp"
#include "Wudgine.Asset/AssetRegistry.hpp"
#include "Debug/Debug.hpp"
#include <fstream>
#include <vector>
#include <stdexcept>
#include <string>
#include <sstream>
#include <nlohmann/json.hpp>

namespace Wudgine::Asset::Mesh {
    
    // Метод для загрузки данных меша из glTF-файла
    MeshData MeshAssetHandler::LoadGltfData(const std::string& filePath) {
        // ... (код LoadGltfData остается без изменений) ...
        MeshData data;
        std::string actualPath;
        int meshIndex = 0;
        size_t hashPos = filePath.find('#');
        if (hashPos != std::string::npos) {
            actualPath = filePath.substr(0, hashPos);
            std::string indexStr = filePath.substr(hashPos + 1);
            std::stringstream ss(indexStr);
            ss >> meshIndex;
        } else {
            actualPath = filePath;
        }

        nlohmann::json gltfJson = LoadJsonFromFile(actualPath);
        if (!gltfJson.contains("meshes") || meshIndex >= gltfJson["meshes"].size()) {
            DEBUG_FATAL_ERROR("Mesh with index " + std::to_string(meshIndex) + " not found in file '" + actualPath + "'", {});
            return data;
        }

        std::string binaryFilePath;
        if (gltfJson.contains("buffers") && !gltfJson["buffers"].empty()) {
            const auto& buffer = gltfJson["buffers"][0];
            if (buffer.contains("uri")) {
                std::string uri = buffer["uri"].get<std::string>();
                binaryFilePath = AssetUtility::GetDirectoryPath(actualPath) + "/" + uri;
            }
        }

        std::vector<char> binaryData;
        if (!binaryFilePath.empty()) {
            binaryData = AssetUtility::ReadFile(binaryFilePath);
        }

        const auto& meshData = gltfJson["meshes"][meshIndex];
        if (meshData.contains("primitives") && !meshData["primitives"].empty()) {
            const auto& primitiveData = meshData["primitives"][0];

            if (primitiveData.contains("attributes")) {
                const auto& attributes = primitiveData["attributes"];

                // Парсинг позиций из бинарных данных
                if (attributes.contains("POSITION")) {
                    int posAccessorIndex = attributes["POSITION"].get<int>();
                    const auto& accessor = gltfJson["accessors"][posAccessorIndex];
                    const auto& bufferView = gltfJson["bufferViews"][accessor["bufferView"].get<int>()];
                    size_t byteOffset = bufferView["byteOffset"].get<size_t>() + accessor.value("byteOffset", 0);
                    size_t count = accessor["count"].get<size_t>();
                    if (byteOffset + count * sizeof(glm::vec3) <= binaryData.size()) {
                        const glm::vec3* posData = reinterpret_cast<const glm::vec3*>(binaryData.data() + byteOffset);
                        data.positions.assign(posData, posData + count);
                    }
                }

                // Парсинг нормалей
                if (attributes.contains("NORMAL")) {
                    int normalAccessorIndex = attributes["NORMAL"].get<int>();
                    const auto& accessor = gltfJson["accessors"][normalAccessorIndex];
                    const auto& bufferView = gltfJson["bufferViews"][accessor["bufferView"].get<int>()];
                    size_t byteOffset = bufferView["byteOffset"].get<size_t>() + accessor.value("byteOffset", 0);
                    size_t count = accessor["count"].get<size_t>();
                    if (byteOffset + count * sizeof(glm::vec3) <= binaryData.size()) {
                        const glm::vec3* normalData = reinterpret_cast<const glm::vec3*>(binaryData.data() + byteOffset);
                        data.normals.assign(normalData, normalData + count);
                    }
                }

                // Парсинг тангентов
                if (attributes.contains("TANGENT")) {
                    int tangentAccessorIndex = attributes["TANGENT"].get<int>();
                    const auto& accessor = gltfJson["accessors"][tangentAccessorIndex];
                    const auto& bufferView = gltfJson["bufferViews"][accessor["bufferView"].get<int>()];
                    size_t byteOffset = bufferView["byteOffset"].get<size_t>() + accessor.value("byteOffset", 0);
                    size_t count = accessor["count"].get<size_t>();
                    if (byteOffset + count * sizeof(glm::vec4) <= binaryData.size()) {
                        const glm::vec4* tangentData = reinterpret_cast<const glm::vec4*>(binaryData.data() + byteOffset);
                        data.tangents.assign(tangentData, tangentData + count);
                    }
                }

                // Парсинг UV
                if (attributes.contains("TEXCOORD_0")) {
                    int texCoordAccessorIndex = attributes["TEXCOORD_0"].get<int>();
                    const auto& accessor = gltfJson["accessors"][texCoordAccessorIndex];
                    const auto& bufferView = gltfJson["bufferViews"][accessor["bufferView"].get<int>()];
                    size_t byteOffset = bufferView["byteOffset"].get<size_t>() + accessor.value("byteOffset", 0);
                    size_t count = accessor["count"].get<size_t>();
                    if (byteOffset + count * sizeof(glm::vec2) <= binaryData.size()) {
                        const glm::vec2* texCoordData = reinterpret_cast<const glm::vec2*>(binaryData.data() + byteOffset);
                        data.texCoords.assign(texCoordData, texCoordData + count);
                    }
                }
            }

            // Парсинг индексов
            if (primitiveData.contains("indices")) {
                int indicesAccessorIndex = primitiveData["indices"].get<int>();
                const auto& accessor = gltfJson["accessors"][indicesAccessorIndex];
                const auto& bufferView = gltfJson["bufferViews"][accessor["bufferView"].get<int>()];
                size_t byteOffset = bufferView["byteOffset"].get<size_t>() + accessor.value("byteOffset", 0);
                size_t count = accessor["count"].get<size_t>();

                // Проверяем тип компонента
                int componentType = accessor["componentType"].get<int>();
                if (componentType == 5123) { // GL_UNSIGNED_SHORT (uint16_t)
                    if (byteOffset + count * sizeof(uint16_t) <= binaryData.size()) {
                        const uint16_t* indicesData = reinterpret_cast<const uint16_t*>(binaryData.data() + byteOffset);
                        data.indices.reserve(count);
                        for (size_t i = 0; i < count; ++i) {
                            data.indices.push_back(indicesData[i]);
                        }
                    }
                } else if (componentType == 5125) { // GL_UNSIGNED_INT (uint32_t)
                    // Ваш оригинальный код, но только для 32-битных индексов
                    if (byteOffset + count * sizeof(uint32_t) <= binaryData.size()) {
                        const uint32_t* indicesData = reinterpret_cast<const uint32_t*>(binaryData.data() + byteOffset);
                        data.indices.insert(data.indices.end(), indicesData, indicesData + count);
                    }
                }
            }
        }
        return data;
    }

    // Метод для загрузки данных меша из вашего кастомного JSON-файла
    MeshData MeshAssetHandler::LoadJsonMesh(const std::string& filePath) {
        nlohmann::json jsonData = LoadJsonFromFile(filePath);
        MeshData data;

        if (jsonData.contains("positions")) {
            const auto& positions = jsonData["positions"];
            for (const auto& pos : positions) {
                data.positions.emplace_back(pos[0], pos[1], pos[2]);
            }
        }

        if (jsonData.contains("normals")) {
            const auto& normals = jsonData["normals"];
            for (const auto& normal : normals) {
                data.normals.emplace_back(normal[0], normal[1], normal[2]);
            }
        }

        if (jsonData.contains("texCoords")) {
            const auto& texCoords = jsonData["texCoords"];
            for (const auto& uv : texCoords) {
                data.texCoords.emplace_back(uv[0], uv[1]);
            }
        }

        if (jsonData.contains("indices")) {
            const auto& indices = jsonData["indices"];
            for (const auto& index : indices) {
                data.indices.push_back(index);
            }
        }

        return data;
    }

    // 🆕 Новый метод для загрузки бинарного меша
    std::shared_ptr<Wudgine::Asset::iAsset> MeshAssetHandler::LoadBinaryMesh(const std::string& filePath) {
        try {
            AssetGUID meshGuid = AssetGUID::FromPath(filePath);
            auto mesh = std::make_shared<Wudgine::Asset::Mesh::MeshAsset>(meshGuid);

            std::ifstream inFile(filePath, std::ios::in | std::ios::binary);
            if (!inFile.is_open()) {
                DEBUG_FATAL_ERROR("Failed to open binary mesh file: " + filePath, nullptr);
                return nullptr;
            }

            // Читаем заголовок
            size_t numVertices = 0;
            size_t numIndices = 0;
            inFile.read(reinterpret_cast<char*>(&numVertices), sizeof(numVertices));
            inFile.read(reinterpret_cast<char*>(&numIndices), sizeof(numIndices));

            auto meshData = mesh->GetData();
            // Читаем данные вершин
            meshData.positions.resize(numVertices);
            inFile.read(reinterpret_cast<char*>(meshData.positions.data()), numVertices * sizeof(glm::vec3));

            meshData.normals.resize(numVertices);
            inFile.read(reinterpret_cast<char*>(meshData.normals.data()), numVertices * sizeof(glm::vec3));

            meshData.texCoords.resize(numVertices);
            inFile.read(reinterpret_cast<char*>(meshData.texCoords.data()), numVertices * sizeof(glm::vec2));

            // Читаем индексы
            meshData.indices.resize(numIndices);
            inFile.read(reinterpret_cast<char*>(meshData.indices.data()), numIndices * sizeof(unsigned short));

            inFile.close();
            return mesh;
        } catch (const std::exception& e) {
            DEBUG_FATAL_ERROR("Failed to load binary mesh from file '" + filePath + "': " + std::string(e.what()), nullptr);
        }
        return nullptr;
    }

    // Главный метод-диспетчер
    std::shared_ptr<Wudgine::Asset::iAsset> MeshAssetHandler::Load(const std::string& filePath, AssetRegistry& assetRegistry) {
        try {
            std::string extension = AssetUtility::getFileExtension(filePath);

            if (extension == "gltf" || extension == "glb") {
                MeshData parsedData = LoadGltfData(filePath);

                AssetGUID meshGuid = AssetGUID::FromPath(filePath);
                auto mesh = std::make_shared<Wudgine::Asset::Mesh::MeshAsset>(meshGuid);
                mesh->SetData(std::move(parsedData));
                DEBUG::Log("parsedData.positions.size() = " + std::to_string(mesh->GetData().positions.size()));
                DEBUG::Log("parsedData.normals.size() = " + std::to_string(mesh->GetData().normals.size()));
                DEBUG::Log("parsedData.texCoords.size() = " + std::to_string(mesh->GetData().texCoords.size()));
                DEBUG::Log("parsedData.indices.size() = " + std::to_string(mesh->GetData().indices.size()));

                return mesh;

            } else if (extension == "jsonmesh") {
                MeshData parsedData = LoadJsonMesh(filePath);

                AssetGUID meshGuid = AssetGUID::FromPath(filePath);

                auto mesh = std::make_shared<Wudgine::Asset::Mesh::MeshAsset>(meshGuid);
                auto meshData = mesh->GetData();
                meshData.positions = std::move(parsedData.positions);
                meshData.normals = std::move(parsedData.normals);
                meshData.texCoords = std::move(parsedData.texCoords);
                meshData.indices = std::move(parsedData.indices);

                return mesh;
            } else if (extension == "binmesh") {
                // Вызываем новый метод для чтения бинарного файла
                return LoadBinaryMesh(filePath);
            }

            DEBUG::Error("Unsupported mesh file extension: " + extension);
            return nullptr;
        } catch (const std::exception& e) {
            DEBUG_FATAL_ERROR("Failed to load mesh from file '" + filePath + "': " + std::string(e.what()), nullptr);
        }
        return nullptr;
    }

}