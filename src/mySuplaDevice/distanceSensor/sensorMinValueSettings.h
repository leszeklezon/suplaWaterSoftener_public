#ifndef SENSOR_MIN_WSOFT_H_
#define SENSOR_MIN_WSOFT_H_

#include "supla/sensor/distance.h"

class SensorMinValueSettings : public Supla::Sensor::Distance
{
public:
    SensorMinValueSettings(double minValue);
    double getValue();
    void setValue(double newValue);
    void updateValueBy(double updateValue);

protected:
    double minValue;
};
#endif