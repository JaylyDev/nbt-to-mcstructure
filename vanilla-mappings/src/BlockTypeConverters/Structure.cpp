#include "BlockTypeConverters/Structure.h"

#include "Data/VanillaData.h"

using BedrockStructureProperties = StructureBlockStates;

JavaStructureProperties JavaStructureProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "mode"),
    };
}

BedrockBlock StructureTypeConverter::convertTyped(const std::string& id, const JavaStructureProperties& properties) const {
    BedrockStructureProperties state{};
    state.structure_block_type = properties.mode.empty() ? "data" : properties.mode;
    return toBedrockBlock(id, state);
}

BedrockBlock StructureTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaStructureProperties::fromMap(properties));
}
