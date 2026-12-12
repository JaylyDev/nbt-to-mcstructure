#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaStructureProperties {
    std::string mode;

    static JavaStructureProperties fromMap(const JavaPropertiesMap& props);
};

class StructureTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaStructureProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
