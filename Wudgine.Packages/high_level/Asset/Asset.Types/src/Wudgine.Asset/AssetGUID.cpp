#include "Wudgine.Asset/AssetGUID.hpp"
#include <string>
#include <sstream>
#include <iomanip>

using namespace Wudgine::Asset;

AssetGUID::AssetGUID() {
    // Generate a new, unique GUID.
    // In a real-world scenario, you might use a more robust
    // method, like a UUID library or a hash of the current time
    // and a counter. Here, we'll just create an empty GUID.
    value = "";
}

AssetGUID::AssetGUID(const std::string& p_guidValue)
        : value(p_guidValue) {
}

const std::string& AssetGUID::ToString() const {
    return value;
}

bool AssetGUID::IsValid() const {
    return !value.empty();
}

bool AssetGUID::operator==(const AssetGUID& p_other) const {
    return value == p_other.value;
}

bool AssetGUID::operator!=(const AssetGUID& p_other) const {
    return value != p_other.value;
}

bool AssetGUID::operator<(const AssetGUID& p_other) const {
    return value < p_other.value;
}

AssetGUID AssetGUID::FromPath(const std::string& p_path) {
    // We'll generate a hash from the path to create a unique GUID.
    // The hash value is a size_t, which we convert to a hexadecimal string
    // to represent the GUID.
    std::hash<std::string> stringHasher;
    size_t hashValue = stringHasher(p_path);

    std::stringstream ss;
    ss << std::hex << std::setw(16) << std::setfill('0') << hashValue;
    return AssetGUID(ss.str());
}