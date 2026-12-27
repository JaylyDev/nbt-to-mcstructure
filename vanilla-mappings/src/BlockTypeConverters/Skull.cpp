#include "BlockTypeConverters/Skull.h"

#include "BlockStateConverters/FacingDirection.h"
#include "Data/VanillaData.h"

using BedrockSkullProperties = SkeletonSkullStates;

JavaSkullProperties JavaSkullProperties::fromMap(const JavaPropertiesMap& /*props*/) {
    return {};
}

JavaWallSkullProperties JavaWallSkullProperties::fromMap(const JavaPropertiesMap& props) {
    return {getProp(props, "facing", "north")};
}

BedrockBlock SkullTypeConverter::convertTyped(const std::string& id, const JavaSkullProperties& /*properties*/) const {
    BedrockSkullProperties states{};
    states.facing_direction = 1;
    return toBedrockBlock(id, states);
}

BedrockBlock SkullTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSkullProperties::fromMap(properties));
}

BedrockBlock WallSkullTypeConverter::convertTyped(const std::string& id, const JavaWallSkullProperties& properties) const {
    BedrockSkullProperties states{};
    states.facing_direction = FacingDirectionStateConverter::fromHorizontalFacing(properties.facing);

    std::string bedrockId = id;
    if (auto pos = bedrockId.find("_wall"); pos != std::string::npos) {
        bedrockId.erase(pos, 5);
    }
    return toBedrockBlock(bedrockId, states);
}

BedrockBlock WallSkullTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWallSkullProperties::fromMap(properties));
}
