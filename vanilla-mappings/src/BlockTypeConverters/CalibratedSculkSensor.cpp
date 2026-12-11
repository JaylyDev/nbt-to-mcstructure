#include "BlockTypeConverters/CalibratedSculkSensor.h"

#include "Data/VanillaData.h"

namespace {
using BedrockCalibratedSculkSensorProperties = CalibratedSculkSensorStates;
}

JavaCalibratedSculkSensorProperties JavaCalibratedSculkSensorProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "south"),
        getProp(props, "power", "0"),
        getProp(props, "sculk_sensor_phase", "inactive"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock CalibratedSculkSensorTypeConverter::convertTyped(const std::string& id, const JavaCalibratedSculkSensorProperties& properties) const {
    BedrockCalibratedSculkSensorProperties state;
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    state.sculk_sensor_phase = 0;

    // sculk_sensor_phase: 0 = inactive, 1 = active, 2 = cooldown
    if (properties.sculk_sensor_phase == "active") {
        state.sculk_sensor_phase = 1;
    } else if (properties.sculk_sensor_phase == "cooldown") {
        state.sculk_sensor_phase = 2;
    }

    return toBedrockBlock(id, state);
}

BedrockBlock CalibratedSculkSensorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCalibratedSculkSensorProperties::fromMap(properties));
}
