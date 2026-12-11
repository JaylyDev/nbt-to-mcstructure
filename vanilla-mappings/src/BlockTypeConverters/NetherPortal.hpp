#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaNetherPortalProperties {
    std::string axis;

    static JavaNetherPortalProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "axis"),
        };
    }
};

using BedrockNetherPortalProperties = EmptyStates;

class NetherPortalTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaNetherPortalProperties& /*properties*/) const {
        BedrockNetherPortalProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaNetherPortalProperties::fromMap(properties));
    }
};
