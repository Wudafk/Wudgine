#pragma once

#include "Wudgine.Asset/iAsset.hpp"

template<typename TAsset>
constexpr bool IsAsset = std::is_base_of_v<Wudgine::Asset::iAsset, TAsset>;
