#include "BlockTypeConverters/TurtleEgg.h"
#include "BlockStateConverters/CrackedState.h"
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

BedrockBlock TurtleEggTypeConverter::convertTyped(const std::string& id, const JavaTurtleEggProperties& properties) const {
    BedrockTurtleEggProperties state{};
    state.cracked_state = CrackedStateConverter::fromHatch(properties.hatch);

    if (properties.eggs == "2") {
        state.turtle_egg_count = "two_egg";
    } else if (properties.eggs == "3") {
        state.turtle_egg_count = "three_egg";
    } else if (properties.eggs == "4") {
        state.turtle_egg_count = "four_egg";
    } else {
        state.turtle_egg_count = "one_egg";
    }
    return toBedrockBlock(id, state);
}

BedrockBlock TurtleEggTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTurtleEggProperties::fromMap(properties));
}
