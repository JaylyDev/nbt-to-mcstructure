#include "BlockTypeConverters/SculkSensor.h"

#include "Data/VanillaData.h"

using BedrockSculkSensorProperties = SculkSensorStates;

JavaSculkSensorProperties JavaSculkSensorProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "power"),
        getProp(props, "sculk_sensor_phase"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock SculkSensorTypeConverter::convertTyped(const std::string& id, const JavaSculkSensorProperties& properties) const {
    BedrockSculkSensorProperties state{};
    if (properties.sculk_sensor_phase == "active") {
        state.sculk_sensor_phase = 1;
    } else if (properties.sculk_sensor_phase == "cooldown") {
        state.sculk_sensor_phase = 2;
    } else {
        state.sculk_sensor_phase = 0;
    }
    return toBedrockBlock(id, state);
}

BedrockBlock SculkSensorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSculkSensorProperties::fromMap(properties));
}
