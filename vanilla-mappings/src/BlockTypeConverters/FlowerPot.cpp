#include "BlockTypeConverters/FlowerPot.h"

#include "Data/VanillaData.h"

using BedrockFlowerPotProperties = FlowerPotStates;

JavaFlowerPotProperties JavaFlowerPotProperties::fromMap(const JavaPropertiesMap& /*props*/) {
    return {};
}

BedrockBlock FlowerPotTypeConverter::convertTyped(const std::string& /*id*/, const JavaFlowerPotProperties& /*properties*/) const {
    BedrockFlowerPotProperties states{};
    states.update_bit = false;
    return toBedrockBlock("minecraft:flower_pot", states);
}

BedrockBlock FlowerPotTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaFlowerPotProperties::fromMap(properties));
}
