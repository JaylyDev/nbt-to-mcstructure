#include "BlockTypeConverters/IceCrystal.h"

#include "Data/VanillaData.h"

using BedrockIceCrystalProperties = IceCrystalStates;

JavaIceCrystalProperties JavaIceCrystalProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock IceCrystalTypeConverter::convertTyped(const std::string& id, const JavaIceCrystalProperties& properties) const {
    BedrockIceCrystalProperties state{};
    if (!properties.facing.empty()) {
        state.minecraft_block_face = properties.facing;
    }
    return toBedrockBlock(id, state);
}

BedrockBlock IceCrystalTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaIceCrystalProperties::fromMap(properties));
}
