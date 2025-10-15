#pragma once

namespace Wudgine::Asset {

    template<typename T>
    class IDataSerializer {
    public:
        virtual ~IDataSerializer() = default;

        virtual bool Serialize(const T &value, SerializationContext &ctx, nlohmann::json &out) const = 0;

        virtual bool Deserialize(const nlohmann::json &in, SerializationContext &ctx, T &out) const = 0;
    };

}