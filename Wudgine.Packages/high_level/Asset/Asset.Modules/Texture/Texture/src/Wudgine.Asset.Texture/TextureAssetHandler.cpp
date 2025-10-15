#include "Wudgine.Asset.Texture/Types/TextureAsset.hpp"
#include "Wudgine.Asset.Texture/Handler/TextureAssetHandler.hpp"
#include "Wudgine.Asset/AssetUtility.hpp"
#include "Wudgine.Asset/AssetRegistry.hpp"
#include "Debug/Debug.hpp"
#include <memory>
#include <vector>

using namespace Wudgine::Asset::Texture;

std::shared_ptr<Wudgine::Asset::iAsset> TextureAssetHandler::Load(const std::string& filePath, AssetRegistry &assetRegistry) {
    try {
        // 1. Создаем уникальный идентификатор для этого ассета
        AssetGUID guid = AssetGUID::FromPath(filePath);

        // 2. Создаем новый экземпляр класса Texture, передавая ему GUID
        auto texture = std::make_shared<Wudgine::Asset::Texture::TextureAsset>(guid);

        // 3. Читаем бинарные данные из файла с помощью вспомогательной функции
        std::vector<char> fileData = AssetUtility::ReadFile(filePath);

        // 4. Сохраняем бинарные данные текстуры в объекте.
        // Используем std::move, чтобы избежать лишнего копирования.
        texture->SetData(std::move(fileData));
        texture->SetPath(filePath);

        // 5. Возвращаем созданный и заполненный ассет
        return texture;
    } catch (const std::exception& e) {
        // Логируем ошибку, связанную с чтением файла.
        DEBUG_FATAL_ERROR("Error loading texture from file '" + filePath + "': " + std::string(e.what()), nullptr);
    }
    return nullptr;
}