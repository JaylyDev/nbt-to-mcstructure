#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaHangingMossProperties {
    std::string tip;

    static JavaHangingMossProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "tip"),
        };
    }
};

using BedrockHangingMossProperties = PaleHangingMossStates;

class HangingMossTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaHangingMossProperties& properties) const {
        BedrockHangingMossProperties state{};
        state.tip = (properties.tip == "true");

        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaHangingMossProperties::fromMap(properties));
    }
};
