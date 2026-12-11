#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaChiseledBookShelfProperties {
    std::string facing;
    std::string slot_0_occupied;
    std::string slot_1_occupied;
    std::string slot_2_occupied;
    std::string slot_3_occupied;
    std::string slot_4_occupied;
    std::string slot_5_occupied;

    static JavaChiseledBookShelfProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "facing", "south"),
            getProp(props, "slot_0_occupied", "false"),
            getProp(props, "slot_1_occupied", "false"),
            getProp(props, "slot_2_occupied", "false"),
            getProp(props, "slot_3_occupied", "false"),
            getProp(props, "slot_4_occupied", "false"),
            getProp(props, "slot_5_occupied", "false"),
        };
    }
};

using BedrockChiseledBookShelfProperties = ChiseledBookshelfStates;

class ChiseledBookShelfTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaChiseledBookShelfProperties& properties) const {
        BedrockChiseledBookShelfProperties state;
        state.direction = 0;

        if (properties.facing == "north") {
            state.direction = 2;
        } else if (properties.facing == "south") {
            state.direction = 0;
        } else if (properties.facing == "west") {
            state.direction = 1;
        } else if (properties.facing == "east") {
            state.direction = 3;
        }

        // 1, 2, 4, 8, 16, 32
        int booksStored = 0;
        if (properties.slot_0_occupied == "true") {
            booksStored += 1;
        }
        if (properties.slot_1_occupied == "true") {
            booksStored += 2;
        }
        if (properties.slot_2_occupied == "true") {
            booksStored += 4;
        }
        if (properties.slot_3_occupied == "true") {
            booksStored += 8;
        }
        if (properties.slot_4_occupied == "true") {
            booksStored += 16;
        }
        if (properties.slot_5_occupied == "true") {
            booksStored += 32;
        }
        state.books_stored = IntRange<0, 63>::fromRuntime(booksStored);

        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaChiseledBookShelfProperties::fromMap(properties));
    }
};
