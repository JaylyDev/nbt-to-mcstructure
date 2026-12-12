#include "BlockTypeConverters/DaylightDetector.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockDaylightDetectorProperties = DaylightDetectorStates;

JavaDaylightDetectorProperties JavaDaylightDetectorProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "inverted"),
        getProp(props, "power", "0"),
    };
}

BedrockBlock DaylightDetectorTypeConverter::convertTyped(const std::string& /*id*/, const JavaDaylightDetectorProperties& properties) const {
    BedrockDaylightDetectorProperties states{};
    states.redstone_signal = parseIntRange<0, 15>(properties.power);

    if (properties.inverted == "true") {
        return toBedrockBlock("minecraft:daylight_detector_inverted", states);
    }
    return toBedrockBlock("minecraft:daylight_detector", states);
}

BedrockBlock DaylightDetectorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaDaylightDetectorProperties::fromMap(properties));
}
