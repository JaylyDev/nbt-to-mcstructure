#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaRotatedPillarProperties {
    std::string axis;

    static JavaRotatedPillarProperties fromMap(const JavaPropertiesMap& props) {
        return {getProp(props, "axis", "y")};
    }
};

using BedrockRotatedPillarProperties = AcaciaLogStates;

class RotatedPillarTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRotatedPillarProperties& properties) const {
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

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaRotatedPillarProperties::fromMap(properties));
    }
};
