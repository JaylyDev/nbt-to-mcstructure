#include "BlockTypeConverters/Crop.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockCropProperties = WheatStates;
}

JavaCropProperties JavaCropProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
    };
}

BedrockBlock CropTypeConverter::convertTyped(const std::string& id, const JavaCropProperties& properties) const {
    BedrockCropProperties state;
    state.growth = parseIntRange<0, 7>(properties.age);
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock CropTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCropProperties::fromMap(properties));
}
