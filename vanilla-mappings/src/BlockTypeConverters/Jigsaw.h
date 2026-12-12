#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaJigsawProperties {
    std::string orientation;

    static JavaJigsawProperties fromMap(const JavaPropertiesMap& props);
};

class JigsawTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaJigsawProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
