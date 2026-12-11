#include "BlockTypeConverters/MossyCarpet.h"

#include "Data/VanillaData.h"

using BedrockMossyCarpetProperties = PaleMossCarpetStates;

JavaMossyCarpetProperties JavaMossyCarpetProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "bottom"),
        getProp(props, "east"),
        getProp(props, "north"),
        getProp(props, "south"),
        getProp(props, "west"),
    };
}

BedrockBlock MossyCarpetTypeConverter::convertTyped(const std::string& id, const JavaMossyCarpetProperties& /*properties*/) const {
    BedrockMossyCarpetProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock MossyCarpetTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaMossyCarpetProperties::fromMap(properties));
}
