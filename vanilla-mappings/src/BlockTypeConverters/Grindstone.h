#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaGrindstoneProperties {
    std::string face;
    std::string facing;

    static JavaGrindstoneProperties fromMap(const JavaPropertiesMap& props);
};

class GrindstoneTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaGrindstoneProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
