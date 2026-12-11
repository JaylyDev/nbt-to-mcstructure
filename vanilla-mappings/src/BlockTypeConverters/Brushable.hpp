#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaBrushableProperties {
    std::string dusted;

    static JavaBrushableProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "dusted", "0"),
        };
    }
};

using BedrockBrushableProperties = SuspiciousGravelStates;

class BrushableTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBrushableProperties& properties) const {
        BedrockBrushableProperties state;
        state.brushed_progress = parseIntRange<0, 3>(properties.dusted);
        state.hanging = false;
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaBrushableProperties::fromMap(properties));
    }
};
