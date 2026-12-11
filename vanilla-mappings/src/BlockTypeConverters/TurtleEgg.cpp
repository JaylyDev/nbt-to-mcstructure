#include "BlockTypeConverters/TurtleEgg.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTurtleEggProperties = TurtleEggStates;
}

JavaTurtleEggProperties JavaTurtleEggProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .eggs = getProp(props, "eggs"),
        .hatch = getProp(props, "hatch"),
    };
}

BedrockBlock TurtleEggTypeConverter::convertTyped(const std::string& id, const JavaTurtleEggProperties& /*properties*/) const {
    BedrockTurtleEggProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock TurtleEggTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTurtleEggProperties::fromMap(properties));
}
