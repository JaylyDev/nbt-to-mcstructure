#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCopperBulbBlockProperties {
    std::string lit;
    std::string powered;

    static JavaCopperBulbBlockProperties fromMap(const JavaPropertiesMap& props);
};

class CopperBulbBlockTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCopperBulbBlockProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
