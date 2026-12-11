#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaFarmlandProperties {
    std::string moisture;

    static JavaFarmlandProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "moisture", "0"),
        };
    }
};

using BedrockFarmlandProperties = FarmlandStates;

class FarmlandTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFarmlandProperties& properties) const {
        BedrockFarmlandProperties state{};
        state.moisturized_amount = parseIntRange<0, 7>(properties.moisture);
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaFarmlandProperties::fromMap(properties));
    }
};
