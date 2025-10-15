#include "Wudgine.Asset.Shader/Types/ShaderAsset.hpp"
#include "Wudgine.Asset.Shader/Handler/ShaderAssetHandler.hpp"
#include "Wudgine.Asset/AssetUtility.hpp"
#include "Wudgine.Asset/AssetRegistry.hpp"
#include "Debug/Debug.hpp"
#include <memory>
#include <vector>

using namespace Wudgine::Asset::Shader;

std::shared_ptr<Wudgine::Asset::iAsset> ShaderAssetHandler::Load(const std::string& filePath, AssetRegistry &assetRegistry) {
    try {
        // 1. Создаем уникальный идентификатор для этого ассета
        AssetGUID guid = AssetGUID::FromPath(filePath);

        // 2. Создаем новый экземпляр класса Shader, передавая ему GUID
        auto shader = std::make_shared<Wudgine::Asset::Shader::ShaderAsset>(guid);

        // 3. Читаем бинарные данные из файла с помощью вспомогательной функции
        std::vector<char> code = AssetUtility::ReadFile(filePath);

        // 4. Сохраняем код шейдера в объекте.
        // Используем std::move, чтобы избежать лишнего копирования.
        shader->SetCode(std::move(code));

        // 5. Возвращаем созданный и заполненный ассет
        return shader;
    } catch (const std::exception& e) {
        // Логируем ошибку, связанную с чтением файла.
        DEBUG_FATAL_ERROR("Error loading shader from file '" + filePath + "': " + std::string(e.what()), nullptr);
    }
    return nullptr;
}