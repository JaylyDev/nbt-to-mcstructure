#include "BlockTypeConverters/Lectern.h"

#include "Data/VanillaData.h"

using BedrockLecternProperties = LecternStates;

JavaLecternProperties JavaLecternProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "has_book"),
        getProp(props, "powered"),
    };
}

BedrockBlock LecternTypeConverter::convertTyped(const std::string& id, const JavaLecternProperties& properties) const {
    BedrockLecternProperties state{};
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    state.powered_bit = (properties.powered == "true");
    return toBedrockBlock(id, state);
}

BedrockBlock LecternTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaLecternProperties::fromMap(properties));
}
