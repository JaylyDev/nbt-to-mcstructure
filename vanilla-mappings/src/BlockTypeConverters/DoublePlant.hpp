#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaDoublePlantProperties {
    std::string half;

    static JavaDoublePlantProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "half"),
        };
    }
};

using BedrockDoublePlantProperties = LargeFernStates;

class DoublePlantTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaDoublePlantProperties& properties) const {
        BedrockDoublePlantProperties state{};
        state.upper_block_bit = (properties.half == "upper");

        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaDoublePlantProperties::fromMap(properties));
    }
};
