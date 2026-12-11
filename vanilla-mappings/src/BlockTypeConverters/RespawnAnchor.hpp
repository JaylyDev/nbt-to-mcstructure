#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaRespawnAnchorProperties {
    std::string charges;

    static JavaRespawnAnchorProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "charges"),
        };
    }
};

using BedrockRespawnAnchorProperties = RespawnAnchorStates;

class RespawnAnchorTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRespawnAnchorProperties& /*properties*/) const {
        BedrockRespawnAnchorProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaRespawnAnchorProperties::fromMap(properties));
    }
};
