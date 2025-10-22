
#include <Arduino.h>
#include "../memory/deviceMemory.h"
#include "sensorMinValueSettings.h"
#include <supla/sensor/distance.h>
DeviceMemory *deviceMemory = new DeviceMemory();

SensorMinValueSettings::SensorMinValueSettings(double minValue)
{
    this->getChannel()->setType(SUPLA_CHANNELTYPE_DISTANCESENSOR);
    this->getChannel()->setDefault(SUPLA_CHANNELFNC_DEPTHSENSOR);
    this->begin();

    double minNotifValue = deviceMemory->read(MEM_ADRESSES::MIN_NOTIF_VALUE);
    if (isnan(minNotifValue))
        this->minValue = minValue;
    else
        this->minValue = minNotifValue;
}

void SensorMinValueSettings::updateValueBy(double updateValue)
{
    this->minValue = this->minValue + updateValue;

    deviceMemory->save(MEM_ADRESSES::MIN_NOTIF_VALUE, this->minValue);

    Serial.printf("Motif %f / Actual %f \n\n", minValue, this->getValue());
}

double SensorMinValueSettings::getValue()
{
    return this->minValue;
};

void SensorMinValueSettings::setValue(double newValue)
{
    if (this->minValue == newValue)
        return;

    this->minValue = newValue;
    this->getChannel()->setNewValue(this->minValue);
};
