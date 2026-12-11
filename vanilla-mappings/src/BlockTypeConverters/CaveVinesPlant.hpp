#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaCaveVinesPlantProperties {
    std::string berries;

    static JavaCaveVinesPlantProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "berries", "false"),
        };
    }
};

using BedrockCaveVinesPlantProperties = CaveVinesBodyWithBerriesStates;

class CaveVinesPlantTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCaveVinesPlantProperties& properties) const {
        BedrockCaveVinesPlantProperties state;
        state.growing_plant_age = 0;
        // implement
        if (properties.berries == "true") {
            return toBedrockBlock("minecraft:cave_vines_body_with_berries", state);
        }
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaCaveVinesPlantProperties::fromMap(properties));
    }
};
