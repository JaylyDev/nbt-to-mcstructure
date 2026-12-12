#include "BlockTypeConverters/TrialSpawner.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTrialSpawnerProperties = TrialSpawnerStates;
}

JavaTrialSpawnerProperties JavaTrialSpawnerProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .ominous = getProp(props, "ominous"),
        .trial_spawner_state = getProp(props, "trial_spawner_state"),
    };
}

BedrockBlock TrialSpawnerTypeConverter::convertTyped(const std::string& id, const JavaTrialSpawnerProperties& properties) const {
    BedrockTrialSpawnerProperties state{};
    state.ominous = (properties.ominous == "true");
    if (properties.trial_spawner_state == "waiting_for_players") {
        state.trial_spawner_state = 1;
    } else if (properties.trial_spawner_state == "active") {
        state.trial_spawner_state = 2;
    } else if (properties.trial_spawner_state == "waiting_for_reward_ejection") {
        state.trial_spawner_state = 3;
    } else if (properties.trial_spawner_state == "ejecting_reward") {
        state.trial_spawner_state = 4;
    } else if (properties.trial_spawner_state == "cooldown") {
        state.trial_spawner_state = 5;
    } else {
        state.trial_spawner_state = 0;
    }
    return toBedrockBlock(id, state);
}

BedrockBlock TrialSpawnerTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTrialSpawnerProperties::fromMap(properties));
}
