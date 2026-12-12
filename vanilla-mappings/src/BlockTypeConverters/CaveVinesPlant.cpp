#include "BlockTypeConverters/CaveVinesPlant.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCaveVinesPlantProperties = CaveVinesBodyWithBerriesStates;
}

JavaCaveVinesPlantProperties JavaCaveVinesPlantProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "berries", "false"),
    };
}

BedrockBlock CaveVinesPlantTypeConverter::convertTyped(const std::string& /*id*/, const JavaCaveVinesPlantProperties& properties) const {
    BedrockCaveVinesPlantProperties state;
    state.growing_plant_age = 0;
    if (properties.berries == "true") {
        return toBedrockBlock("minecraft:cave_vines_body_with_berries", state);
    }
    return toBedrockBlock("minecraft:cave_vines", state);
}

BedrockBlock CaveVinesPlantTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCaveVinesPlantProperties::fromMap(properties));
}
