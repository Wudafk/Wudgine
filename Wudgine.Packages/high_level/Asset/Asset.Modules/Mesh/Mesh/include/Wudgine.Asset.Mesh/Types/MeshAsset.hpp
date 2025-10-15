#pragma once

#include "Wudgine.Asset/iAsset.hpp"
#include "Wudgine.Asset/AssetGUID.hpp"
#include "MeshId.hpp"
#include "MeshData.hpp"
#include <vector>

namespace Wudgine::Asset::Mesh {

struct MeshAsset : public Wudgine::Asset::iAsset {
public:
    explicit MeshAsset(Wudgine::Asset::AssetGUID guid) : id(guid) {}

    MeshId id;

    [[nodiscard]] const MeshId &getId() const override { return id; }
    [[nodiscard]] const MeshId &GetId() const { return id; }

    std::string GetTypeName() const override { return "Mesh"; }

    void SetData(MeshData &&data) {
        m_data = data;
    }

    const MeshData& GetData() const {
        return m_data;
    }

private:
    MeshData m_data;

};

}