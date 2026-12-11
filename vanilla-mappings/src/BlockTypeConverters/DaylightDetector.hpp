#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaDaylightDetectorProperties {
    std::string inverted;
    std::string power;

    static JavaDaylightDetectorProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "inverted"),
            getProp(props, "power", "0"),
        };
    }
};

using BedrockDaylightDetectorProperties = DaylightDetectorStates;

class DaylightDetectorTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& /*id*/, const JavaDaylightDetectorProperties& properties) const {
        BedrockDaylightDetectorProperties states{};
        states.redstone_signal = parseIntRange<0, 15>(properties.power);

        if (properties.inverted == "true") {
            return toBedrockBlock("minecraft:daylight_detector_inverted", states);
        }
        return toBedrockBlock("minecraft:daylight_detector", states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaDaylightDetectorProperties::fromMap(properties));
    }
};
