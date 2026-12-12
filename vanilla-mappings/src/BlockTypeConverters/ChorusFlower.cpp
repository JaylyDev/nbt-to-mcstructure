#include "BlockTypeConverters/ChorusFlower.h"

#include "Data/VanillaData.h"

namespace {
using BedrockChorusFlowerProperties = ChorusFlowerStates;
}

JavaChorusFlowerProperties JavaChorusFlowerProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age", "0"),
    };
}

BedrockBlock ChorusFlowerTypeConverter::convertTyped(const std::string& id, const JavaChorusFlowerProperties& properties) const {
    BedrockChorusFlowerProperties state;
    state.age = 0;

    if (properties.age == "0") {
        state.age = 0;
    } else if (properties.age == "1") {
        state.age = 1;
    } else if (properties.age == "2") {
        state.age = 2;
    } else if (properties.age == "3") {
        state.age = 3;
    } else if (properties.age == "4") {
        state.age = 4;
    } else if (properties.age == "5") {
        state.age = 5;
    }

    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock ChorusFlowerTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaChorusFlowerProperties::fromMap(properties));
}
