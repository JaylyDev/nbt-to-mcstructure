#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaSculkCatalystProperties {
    std::string bloom;

    static JavaSculkCatalystProperties fromMap(const JavaPropertiesMap& props);
};

class SculkCatalystTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSculkCatalystProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
