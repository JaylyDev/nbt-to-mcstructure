#include "BlockTypeConverters/MangroveLeaves.h"

#include "Data/VanillaData.h"

using BedrockMangroveLeavesProperties = MangroveLeavesStates;

JavaMangroveLeavesProperties JavaMangroveLeavesProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "distance"),
        getProp(props, "persistent"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock MangroveLeavesTypeConverter::convertTyped(const std::string& id, const JavaMangroveLeavesProperties& properties) const {
    BedrockMangroveLeavesProperties state{};
    state.persistent_bit = (properties.persistent == "true");
    state.update_bit = false;
    return toBedrockBlock(id, state);
}

BedrockBlock MangroveLeavesTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaMangroveLeavesProperties::fromMap(properties));
}
