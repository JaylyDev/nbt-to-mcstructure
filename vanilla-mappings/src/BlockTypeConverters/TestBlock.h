#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTestBlockProperties {
    std::string mode;

    static JavaTestBlockProperties fromMap(const JavaPropertiesMap& props);
};

class TestBlockTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTestBlockProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
