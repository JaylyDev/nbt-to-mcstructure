#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaVaultProperties {
    std::string facing;
    std::string ominous;
    std::string vault_state;

    static JavaVaultProperties fromMap(const JavaPropertiesMap& props);
};

class VaultTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaVaultProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
