#include "BlockTypeConverters/CopperBulbBlock.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCopperBulbBlockProperties = WaxedCopperBulbStates;
}

JavaCopperBulbBlockProperties JavaCopperBulbBlockProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "lit", "false"),
        getProp(props, "powered", "false"),
    };
}

BedrockBlock CopperBulbBlockTypeConverter::convertTyped(const std::string& id, const JavaCopperBulbBlockProperties& properties) const {
    BedrockCopperBulbBlockProperties state;
    state.lit = (properties.lit == "true");
    state.powered_bit = (properties.powered == "true");
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock CopperBulbBlockTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCopperBulbBlockProperties::fromMap(properties));
}
