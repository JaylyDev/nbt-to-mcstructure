#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaEndPortalFrameProperties {
    std::string eye;
    std::string facing;

    static JavaEndPortalFrameProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "eye"),
            getProp(props, "facing"),
        };
    }
};

using BedrockEndPortalFrameProperties = EndPortalFrameStates;

class EndPortalFrameTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaEndPortalFrameProperties& properties) const {
        BedrockEndPortalFrameProperties state{};
        if (!properties.facing.empty()) {
            state.minecraft_cardinal_direction = properties.facing;
        }
        state.end_portal_eye_bit = (properties.eye == "true");

        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaEndPortalFrameProperties::fromMap(properties));
    }
};
