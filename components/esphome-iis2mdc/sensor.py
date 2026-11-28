import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import sensor
from esphome.const import UNIT_MICROTESLA, ICON_MAGNET

iis2mdc_ns = cg.esphome_ns.namespace("iis2mdc")
IIS2MDCSensorComponent = iis2mdc_ns.class_("IIS2MDCSensorComponent", cg.PollingComponent)

CONFIG_SCHEMA = cv.Schema({
    cv.GenerateID(): cv.declare_id(IIS2MDCSensorComponent),
    cv.Optional("field_strength_x"): sensor.sensor_schema(unit_of_measurement=UNIT_MICROTESLA, icon=ICON_MAGNET, accuracy_decimals=1),
    cv.Optional("field_strength_y"): sensor.sensor_schema(unit_of_measurement=UNIT_MICROTESLA, icon=ICON_MAGNET, accuracy_decimals=1),
    cv.Optional("field_strength_z"): sensor.sensor_schema(unit_of_measurement=UNIT_MICROTESLA, icon=ICON_MAGNET, accuracy_decimals=1),
}).extend(cv.polling_component_schema("60s"))

async def to_code(config):
    var = cg.new_Pvariable(config[cv.GenerateID()])
    await cg.register_component(var, config)
    for axis, setter in [("field_strength_x", var.set_x_sensor), ("field_strength_y", var.set_y_sensor), ("field_strength_z", var.set_z_sensor)]:
        if axis in config:
            sens = await sensor.new_sensor(config[axis])
            cg.add(setter(sens))