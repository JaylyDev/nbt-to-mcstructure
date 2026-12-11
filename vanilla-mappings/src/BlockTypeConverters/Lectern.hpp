#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaLecternProperties {
    std::string facing;
    std::string has_book;
    std::string powered;

    static JavaLecternProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing"),
            getProp(props, "has_book"),
            getProp(props, "powered"),
        };
    }
};

using BedrockLecternProperties = LecternStates;

class LecternTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLecternProperties& /*properties*/) const {
        BedrockLecternProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaLecternProperties::fromMap(properties));
    }
};
