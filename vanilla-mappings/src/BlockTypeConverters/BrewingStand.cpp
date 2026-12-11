#include "BlockTypeConverters/BrewingStand.h"

#include "Data/VanillaData.h"

namespace {
using BedrockBrewingStandProperties = BrewingStandStates;
}

JavaBrewingStandProperties JavaBrewingStandProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "has_bottle_0", "false"),
        getProp(props, "has_bottle_1", "false"),
        getProp(props, "has_bottle_2", "false"),
    };
}

BedrockBlock BrewingStandTypeConverter::convertTyped(const std::string& id, const JavaBrewingStandProperties& properties) const {
    BedrockBrewingStandProperties state;
    state.brewing_stand_slot_a_bit = (properties.has_bottle_0 == "true");
    state.brewing_stand_slot_b_bit = (properties.has_bottle_1 == "true");
    state.brewing_stand_slot_c_bit = (properties.has_bottle_2 == "true");
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock BrewingStandTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBrewingStandProperties::fromMap(properties));
}
