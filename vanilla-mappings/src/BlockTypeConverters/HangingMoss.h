#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaHangingMossProperties {
    std::string tip;

    static JavaHangingMossProperties fromMap(const JavaPropertiesMap& props);
};

class HangingMossTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaHangingMossProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
