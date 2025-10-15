#pragma once
#include <string>
#include <memory>
#include "AssetId.hpp"

namespace Wudgine::Asset {

    struct iAsset {
    public:
        virtual ~iAsset() = default;

        virtual std::string GetTypeName() const = 0;

        virtual const AssetId& getId() const = 0;
    };

}