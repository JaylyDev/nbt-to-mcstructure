#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaGlazedTerracottaProperties {
    std::string facing;

    static JavaGlazedTerracottaProperties fromMap(const JavaPropertiesMap& props);
};

class GlazedTerracottaTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaGlazedTerracottaProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
