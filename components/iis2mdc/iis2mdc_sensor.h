#pragma once
#include "esphome/core/component.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/i2c/i2c.h"

namespace esphome
{
    namespace iis2mdc
    {

        class IIS2MDCSensorComponent : public PollingComponent, public i2c::I2CDevice
        {
        public:
            void set_x_sensor(sensor::Sensor *s) { x_sensor_ = s; }
            void set_y_sensor(sensor::Sensor *s) { y_sensor_ = s; }
            void set_z_sensor(sensor::Sensor *s) { z_sensor_ = s; }

            void setup() override
            {
                // CFG_REG_A (0x60): 0x80 = Temp compensation enabled, continuous mode, 10 Hz
                if (!this->write_byte(0x60, 0x80))
                {
                    this->mark_failed();
                    return;
                }
                // CFG_REG_C (0x62): 0x10 = Block Data Update (BDU) enabled
                this->write_byte(0x62, 0x10);
            }

            void update() override
            {
                uint8_t data[6];
                // Read all 6 output registers (0x68 to 0x6D)
                if (!this->read_bytes(0x68, data, 6))
                {
                    this->status_set_warning();
                    return;
                }
                this->status_clear_warning();

                int16_t raw_x = (int16_t)((data[1] << 8) | data[0]);
                int16_t raw_y = (int16_t)((data[3] << 8) | data[2]);
                int16_t raw_z = (int16_t)((data[5] << 8) | data[4]);

                // Sensitivity is 1.5 mG/LSB = 0.15 µT/LSB
                if (x_sensor_ != nullptr)
                    x_sensor_->publish_state(raw_x * 0.15f);
                if (y_sensor_ != nullptr)
                    y_sensor_->publish_state(raw_y * 0.15f);
                if (z_sensor_ != nullptr)
                    z_sensor_->publish_state(raw_z * 0.15f);
            }

        protected:
            sensor::Sensor *x_sensor_{nullptr};
            sensor::Sensor *y_sensor_{nullptr};
            sensor::Sensor *z_sensor_{nullptr};
        };

    } // namespace iis2mdc
} // namespace esphome