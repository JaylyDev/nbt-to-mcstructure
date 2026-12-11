#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaPitcherCropProperties {
    std::string age;
    std::string half;

    static JavaPitcherCropProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "age"),
            getProp(props, "half"),
        };
    }
};

using BedrockPitcherCropProperties = PitcherCropStates;

class PitcherCropTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaPitcherCropProperties& /*properties*/) const {
        BedrockPitcherCropProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaPitcherCropProperties::fromMap(properties));
    }
};
