#include "BlockTypeConverters/Vault.h"
#include "Data/VanillaData.h"

namespace {
using BedrockVaultProperties = VaultStates;
}

JavaVaultProperties JavaVaultProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .facing = getProp(props, "facing"),
        .ominous = getProp(props, "ominous"),
        .vault_state = getProp(props, "vault_state"),
    };
}

BedrockBlock VaultTypeConverter::convertTyped(const std::string& id, const JavaVaultProperties& properties) const {
    BedrockVaultProperties state{};
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    state.ominous = (properties.ominous == "true");
    state.vault_state = properties.vault_state.empty() ? "inactive" : properties.vault_state;
    return toBedrockBlock(id, state);
}

BedrockBlock VaultTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaVaultProperties::fromMap(properties));
}
