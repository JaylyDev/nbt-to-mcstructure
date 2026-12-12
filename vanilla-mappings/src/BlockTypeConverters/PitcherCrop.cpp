#include "BlockTypeConverters/PitcherCrop.h"

#include "Data/VanillaData.h"

using BedrockPitcherCropProperties = PitcherCropStates;

JavaPitcherCropProperties JavaPitcherCropProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age"),
        getProp(props, "half"),
    };
}

BedrockBlock PitcherCropTypeConverter::convertTyped(const std::string& id, const JavaPitcherCropProperties& properties) const {
    BedrockPitcherCropProperties state{};
    state.upper_block_bit = (properties.half == "upper");
    if (properties.age == "0") {
        state.growth = 0;
    } else if (properties.age == "1") {
        state.growth = 1;
    } else if (properties.age == "2") {
        state.growth = 3;
    } else if (properties.age == "3") {
        state.growth = 5;
    } else if (properties.age == "4") {
        state.growth = 7;
    }
    return toBedrockBlock(id, state);
}

BedrockBlock PitcherCropTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaPitcherCropProperties::fromMap(properties));
}
