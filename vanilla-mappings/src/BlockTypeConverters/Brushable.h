#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBrushableProperties {
    std::string dusted;

    static JavaBrushableProperties fromMap(const JavaPropertiesMap& props);
};

class BrushableTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBrushableProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
