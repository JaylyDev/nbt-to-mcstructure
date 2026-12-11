#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaChiseledBookShelfProperties {
    std::string facing;
    std::string slot_0_occupied;
    std::string slot_1_occupied;
    std::string slot_2_occupied;
    std::string slot_3_occupied;
    std::string slot_4_occupied;
    std::string slot_5_occupied;

    static JavaChiseledBookShelfProperties fromMap(const JavaPropertiesMap& props);
};

class ChiseledBookShelfTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaChiseledBookShelfProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
