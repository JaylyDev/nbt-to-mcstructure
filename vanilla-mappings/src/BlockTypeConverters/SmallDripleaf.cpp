#include "BlockTypeConverters/SmallDripleaf.h"

#include "Data/VanillaData.h"

using BedrockSmallDripleafProperties = EmptyStates;

JavaSmallDripleafProperties JavaSmallDripleafProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing"),
        getProp(props, "half"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock SmallDripleafTypeConverter::convertTyped(const std::string& id, const JavaSmallDripleafProperties& /*properties*/) const {
    BedrockSmallDripleafProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock SmallDripleafTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSmallDripleafProperties::fromMap(properties));
}
