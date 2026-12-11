#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaGrindstoneProperties {
    std::string face;
    std::string facing;

    static JavaGrindstoneProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "face"),
            getProp(props, "facing"),
        };
    }
};

using BedrockGrindstoneProperties = GrindstoneStates;

class GrindstoneTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaGrindstoneProperties& properties) const {
        BedrockGrindstoneProperties state{};
        state.direction = 0;
        state.attachment = "standing";

        if (properties.facing == "south") {
            state.direction = 0;
        } else if (properties.facing == "west") {
            state.direction = 1;
        } else if (properties.facing == "north") {
            state.direction = 2;
        } else if (properties.facing == "east") {
            state.direction = 3;
        }

        if (properties.face == "floor") {
            state.attachment = "standing";
        } else if (properties.face == "wall") {
            state.attachment = "side";
        } else if (properties.face == "ceiling") {
            state.attachment = "hanging";
        }

        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaGrindstoneProperties::fromMap(properties));
    }
};
