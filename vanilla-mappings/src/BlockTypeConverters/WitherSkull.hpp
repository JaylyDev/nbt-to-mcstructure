#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaWitherSkullProperties {
    std::string powered;
    std::string rotation;

    static JavaWitherSkullProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .powered = getProp(props, "powered"),
            .rotation = getProp(props, "rotation"),
        };
    }
};

using BedrockWitherSkullProperties = WitherSkeletonSkullStates;

class WitherSkullTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWitherSkullProperties& /*properties*/) const {
        BedrockWitherSkullProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWitherSkullProperties::fromMap(properties));
    }
};
