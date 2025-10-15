#pragma once

#include "Wudgine.Asset/AssetGUID.hpp"
#include "Wudgine.Asset/AssetId.hpp"

namespace Wudgine::Asset::Shader {

    struct ShaderId : public Wudgine::Asset::AssetId {
        ShaderId() = default;

        explicit ShaderId(const Wudgine::Asset::AssetGUID &guid) : AssetId(guid) {}
    };

}
namespace std {
    template<>
    struct hash<Wudgine::Asset::Shader::ShaderId> {
        size_t operator()(const Wudgine::Asset::Shader::ShaderId &shaderId) const {
            return hash<Wudgine::Asset::AssetGUID>()(shaderId.GetGUID());
        }
    };
}