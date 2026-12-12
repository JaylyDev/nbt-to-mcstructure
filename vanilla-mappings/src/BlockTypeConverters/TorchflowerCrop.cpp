#include "BlockTypeConverters/TorchflowerCrop.h"
#include "Data/VanillaData.h"
#include "Types/IntRange.h"

namespace {
using BedrockTorchflowerCropProperties = TorchflowerCropStates;
}

JavaTorchflowerCropProperties JavaTorchflowerCropProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .age = getProp(props, "age"),
    };
}

BedrockBlock TorchflowerCropTypeConverter::convertTyped(const std::string& id, const JavaTorchflowerCropProperties& properties) const {
    BedrockTorchflowerCropProperties state{};
    state.growth = (properties.age == "1") ? IntRange<0, 7>{4} : IntRange<0, 7>{0};
    return toBedrockBlock(id, state);
}

BedrockBlock TorchflowerCropTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTorchflowerCropProperties::fromMap(properties));
}
