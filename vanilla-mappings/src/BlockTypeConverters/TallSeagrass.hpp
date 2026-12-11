#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaTallSeagrassProperties {
    std::string half;

    static JavaTallSeagrassProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .half = getProp(props, "half"),
        };
    }
};

using BedrockTallSeagrassProperties = EmptyStates;

class TallSeagrassTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTallSeagrassProperties& /*properties*/) const {
        BedrockTallSeagrassProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTallSeagrassProperties::fromMap(properties));
    }
};
