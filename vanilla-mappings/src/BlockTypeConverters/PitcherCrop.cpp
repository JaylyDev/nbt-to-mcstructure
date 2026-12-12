#include "BlockTypeConverters/PitcherCrop.h"

#include "Data/VanillaData.h"

using BedrockPitcherCropProperties = PitcherCropStates;

JavaPitcherCropProperties JavaPitcherCropProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age"),
        getProp(props, "half"),
    };
}

BedrockBlock PitcherCropTypeConverter::convertTyped(const std::string& id, const JavaPitcherCropProperties& /*properties*/) const {
    BedrockPitcherCropProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock PitcherCropTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaPitcherCropProperties::fromMap(properties));
}
