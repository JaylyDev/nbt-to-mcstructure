#include "BlockTypeConverters/Smoker.h"

#include "Data/VanillaData.h"

using BedrockSmokerProperties = SmokerStates;

JavaSmokerProperties JavaSmokerProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "lit"),
    };
}

BedrockBlock SmokerTypeConverter::convertTyped(const std::string& id, const JavaSmokerProperties& properties) const {
    BedrockSmokerProperties state{};
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    if (properties.lit == "true") {
        return toBedrockBlock("minecraft:lit_smoker", state);
    }
    return toBedrockBlock(id, state);
}

BedrockBlock SmokerTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSmokerProperties::fromMap(properties));
}
