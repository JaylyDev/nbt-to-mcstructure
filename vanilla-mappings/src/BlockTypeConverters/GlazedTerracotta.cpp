#include "BlockTypeConverters/GlazedTerracotta.h"

#include "BlockStateConverters/FacingDirection.h"
#include "Data/VanillaData.h"

using BedrockGlazedTerracottaProperties = BlackGlazedTerracottaStates;

JavaGlazedTerracottaProperties JavaGlazedTerracottaProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
    };
}

BedrockBlock GlazedTerracottaTypeConverter::convertTyped(const std::string& id, const JavaGlazedTerracottaProperties& properties) const {
    BedrockGlazedTerracottaProperties state{};
    state.facing_direction = FacingDirectionStateConverter::fromHorizontalFacing(properties.facing);

    const std::string bedrockId = id == "minecraft:light_gray_glazed_terracotta"
        ? "minecraft:silver_glazed_terracotta"
        : id;
    return toBedrockBlock(bedrockId, state);
}

BedrockBlock GlazedTerracottaTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaGlazedTerracottaProperties::fromMap(properties));
}
