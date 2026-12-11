#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaGlazedTerracottaProperties {
    std::string facing;

    static JavaGlazedTerracottaProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
        };
    }
};

using BedrockGlazedTerracottaProperties = BlackGlazedTerracottaStates;

class GlazedTerracottaTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaGlazedTerracottaProperties& properties) const {
        BedrockGlazedTerracottaProperties state{};
        state.facing_direction = 0;

        if (properties.facing == "north") {
            state.facing_direction = 2;
        } else if (properties.facing == "south") {
            state.facing_direction = 3;
        } else if (properties.facing == "west") {
            state.facing_direction = 4;
        } else if (properties.facing == "east") {
            state.facing_direction = 5;
        }

        const std::string bedrockId = id == "minecraft:light_gray_glazed_terracotta"
            ? "minecraft:silver_glazed_terracotta"
            : id;
        return toBedrockBlock(bedrockId, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaGlazedTerracottaProperties::fromMap(properties));
    }
};
