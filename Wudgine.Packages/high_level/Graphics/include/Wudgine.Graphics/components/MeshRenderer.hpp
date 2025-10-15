#pragma once

//#src "Core/Vector3.hpp" // Предполагаем, что Core::Vector3 существует и является POD
#include "Wudgine.Math/Math.hpp"

#include "ECS/meta/MetaPropertyNamesMap.hpp"
#include "ECS/api/iComponent.hpp"
#include "entt/meta/factory.hpp"
#include "Wudgine.Asset.Material/Types/MaterialId.hpp"
#include "Wudgine.Asset.Mesh/Types/MeshId.hpp"

using namespace ECS;

namespace Gameplay {
    using MeshId = Wudgine::Asset::Mesh::MeshId;
    using MaterialId = Wudgine::Asset::Material::MaterialId;
    struct MeshRenderer {
        MeshId meshId;
        MaterialId materialId;

        // Конструкторы, если нужны для ctor<float, float, float>()
        MeshRenderer() : meshId(), materialId() {
        }
        // Конструкторы, если нужны для ctor<float, float, float>()
        MeshRenderer(MeshId meshId, MaterialId materialId) : meshId(meshId), materialId(materialId) {
        }

        // This static method provides the offsets directly.
        static std::array<std::size_t, 2> GetOffsets() {
            return {
                offsetof(MeshRenderer, meshId),
                offsetof(MeshRenderer, materialId),
            };
        }

        static void RegisterMeta() {
            entt::meta_factory<Gameplay::MeshRenderer>()
                    .type(entt::hashed_string("Gameplay::MeshRenderer"))
                    .ctor<MeshId, MaterialId>()
                    .data<&MeshRenderer::meshId>(MetaPropertyNamesMap::Register("meshId"))
                    .data<&MeshRenderer::materialId>(MetaPropertyNamesMap::Register("materialId"));
                    // .custom<std::vector<std::size_t>>(std::vector<std::size_t>{
                    //     offsetof(Position, x),
                    //     offsetof(Position, y),
                    //     offsetof(Position, z)
                    // });
        }
    };
}
