#include "BlockTypeConverters/Farmland.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockFarmlandProperties = FarmlandStates;

JavaFarmlandProperties JavaFarmlandProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "moisture", "0"),
    };
}

BedrockBlock FarmlandTypeConverter::convertTyped(const std::string& id, const JavaFarmlandProperties& properties) const {
    BedrockFarmlandProperties state{};
    state.moisturized_amount = parseIntRange<0, 7>(properties.moisture);
    return toBedrockBlock(id, state);
}

BedrockBlock FarmlandTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaFarmlandProperties::fromMap(properties));
}
