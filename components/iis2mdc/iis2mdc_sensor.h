#pragma once
#include "esphome/core/component.h"
#include "esphome/components/sensor/sensor.h"
#include <Wire.h>

namespace esphome
{
    namespace iis2mdc
    {

        class IIS2MDCSensorComponent : public PollingComponent
        {
        public:
            void set_x_sensor(sensor::Sensor *s) { x_sensor_ = s; }
            void set_y_sensor(sensor::Sensor *s) { y_sensor_ = s; }
            void set_z_sensor(sensor::Sensor *s) { z_sensor_ = s; }

            void setup() override
            {
                Wire.begin();
                magneto_ = new IIS2MDCSensor(&Wire);
                magneto_->begin();
                magneto_->Enable();
            }

            void update() override
            {
                int32_t mag[3];
                if (magneto_->GetAxes(mag) == 0)
                {
                    // Convert milligauss (mG) to microtesla (µT)
                    if (x_sensor_ != nullptr)
                        x_sensor_->publish_state(mag[0] * 0.1f);
                    if (y_sensor_ != nullptr)
                        y_sensor_->publish_state(mag[1] * 0.1f);
                    if (z_sensor_ != nullptr)
                        z_sensor_->publish_state(mag[2] * 0.1f);
                }
            }

        protected:
            IIS2MDCSensor *magneto_{nullptr};
            sensor::Sensor *x_sensor_{nullptr};
            sensor::Sensor *y_sensor_{nullptr};
            sensor::Sensor *z_sensor_{nullptr};
        };

    } // namespace iis2mdc
} // namespace esphome