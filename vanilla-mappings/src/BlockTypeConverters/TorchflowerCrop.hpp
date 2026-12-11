#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaTorchflowerCropProperties {
    std::string age;

    static JavaTorchflowerCropProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .age = getProp(props, "age"),
        };
    }
};

using BedrockTorchflowerCropProperties = TorchflowerCropStates;

class TorchflowerCropTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTorchflowerCropProperties& /*properties*/) const {
        BedrockTorchflowerCropProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTorchflowerCropProperties::fromMap(properties));
    }
};
