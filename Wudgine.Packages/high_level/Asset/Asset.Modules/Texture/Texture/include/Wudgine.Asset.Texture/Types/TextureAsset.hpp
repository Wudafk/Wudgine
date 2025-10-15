#pragma once

#include "Wudgine.Asset/iAsset.hpp"
#include "Wudgine.Asset/AssetGUID.hpp"
#include "TextureId.hpp"
#include <vector>

namespace Wudgine::Asset::Texture {


struct TextureAsset : public Wudgine::Asset::iAsset {
public:
    enum Format {
        R8G8B8A8_SRGB,
        B8G8R8A8_UNORM
    };

    explicit TextureAsset(Wudgine::Asset::AssetGUID guid) : id(guid) {}

    TextureId id;

    [[nodiscard]] const TextureId &getId() const override { return id; }

    std::string GetTypeName() const override { return "Texture"; }

    Format format = R8G8B8A8_SRGB;

    // ✅ Метод для установки бинарных данных текстуры
    void SetData(std::vector<char>&& data) {
        m_data = std::move(data);
    }
    // ✅ Метод для установки бинарных данных текстуры
    void SetPath(std::string path) {
        m_path = path;
    }

    // ✅ Геттер для получения бинарных данных
    const std::vector<char>& GetData() const {
        return m_data;
    }

    // ✅ Геттер для получения бинарных данных
    const std::string GetPath() const {
        return m_path;
    }

private:
    std::vector<char> m_data;
    std::string m_path;

};

}