#include "BlockTypeConverters/RotatedPillar.h"

#include "Data/VanillaData.h"

using BedrockRotatedPillarProperties = AcaciaLogStates;

JavaRotatedPillarProperties JavaRotatedPillarProperties::fromMap(const JavaPropertiesMap& props) {
    return {getProp(props, "axis", "y")};
}

BedrockBlock RotatedPillarTypeConverter::convertTyped(const std::string& id, const JavaRotatedPillarProperties& properties) const {
    const std::string axis = properties.axis.empty() ? "y" : properties.axis;
    if (id == "minecraft:bone_block") {
        BoneBlockStates boneStates{};
        boneStates.deprecated = 0;
        boneStates.pillar_axis = axis;
        return toBedrockBlock(id, boneStates);
    }
    BedrockRotatedPillarProperties states{};
    states.pillar_axis = axis;
    return toBedrockBlock(id, states);
}

BedrockBlock RotatedPillarTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaRotatedPillarProperties::fromMap(properties));
}
