#include "BlockTypeConverters/TorchflowerCrop.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTorchflowerCropProperties = TorchflowerCropStates;
}

JavaTorchflowerCropProperties JavaTorchflowerCropProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .age = getProp(props, "age"),
    };
}

BedrockBlock TorchflowerCropTypeConverter::convertTyped(const std::string& id, const JavaTorchflowerCropProperties& /*properties*/) const {
    BedrockTorchflowerCropProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock TorchflowerCropTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTorchflowerCropProperties::fromMap(properties));
}
