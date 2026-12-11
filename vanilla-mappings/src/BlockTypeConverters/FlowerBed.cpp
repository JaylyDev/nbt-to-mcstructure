#include "BlockTypeConverters/FlowerBed.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockFlowerBedProperties = PinkPetalsStates;

JavaFlowerBedProperties JavaFlowerBedProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "flower_amount", "1"),
    };
}

BedrockBlock FlowerBedTypeConverter::convertTyped(const std::string& id, const JavaFlowerBedProperties& properties) const {
    BedrockFlowerBedProperties state{};
    const int amount = properties.flower_amount.empty() ? 1 : std::stoi(properties.flower_amount);
    state.growth = IntRange<0, 7>::fromRuntime(amount - 1);
    if (!properties.facing.empty()) {
        state.minecraft_cardinal_direction = properties.facing;
    }
    return toBedrockBlock(id, state);
}

BedrockBlock FlowerBedTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaFlowerBedProperties::fromMap(properties));
}
