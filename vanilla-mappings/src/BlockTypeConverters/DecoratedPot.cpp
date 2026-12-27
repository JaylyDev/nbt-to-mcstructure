#include "BlockTypeConverters/DecoratedPot.h"

#include "BlockStateConverters/Direction.h"
#include "Data/VanillaData.h"

using BedrockDecoratedPotProperties = DecoratedPotStates;

JavaDecoratedPotProperties JavaDecoratedPotProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "cracked"),
        getProp(props, "facing"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock DecoratedPotTypeConverter::convertTyped(const std::string& id, const JavaDecoratedPotProperties& properties) const {
    BedrockDecoratedPotProperties state{};
    state.direction = DirectionStateConverter::fromNorthEastSouthWest(properties.facing);

    return toBedrockBlock(id, state);
}

BedrockBlock DecoratedPotTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaDecoratedPotProperties::fromMap(properties));
}
