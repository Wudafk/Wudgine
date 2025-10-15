#pragma once

#include "Wudgine.Asset/iAsset.hpp"
#include "Wudgine.Asset/AssetGUID.hpp"
#include "ShaderId.hpp"
#include <vector>

namespace Wudgine::Asset::Shader {

struct ShaderAsset : public Wudgine::Asset::iAsset {
public:
    explicit ShaderAsset(Wudgine::Asset::AssetGUID guid) : id(guid) {}

    ShaderId id;

    [[nodiscard]] const ShaderId &getId() const override { return id; }

    std::string GetTypeName() const override { return "Shader"; }

    // Метод для установки кода шейдера
    void SetCode(std::vector<char>&& code) {
        m_code = std::move(code);
    }

    // Геттер для получения кода шейдера
    const std::vector<char>& GetCode() const {
        return m_code;
    }

private:
    std::vector<char> m_code;

};

}