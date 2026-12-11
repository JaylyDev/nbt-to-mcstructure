#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaComposterProperties {
    std::string level;

    static JavaComposterProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "level", "0"),
        };
    }
};

using BedrockComposterProperties = ComposterStates;

class ComposterTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaComposterProperties& properties) const {
        BedrockComposterProperties state;
        state.composter_fill_level = parseIntRange<0, 8>(properties.level);
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaComposterProperties::fromMap(properties));
    }
};
