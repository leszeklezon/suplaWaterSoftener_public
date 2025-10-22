/*
 Copyright (C) leszeklezon

 This program is free software; you can redistribute it and/or
 modify it under the terms of the GNU General Public License
 as published by the Free Software Foundation; either version 2
 of the License, or (at your option) any later version.
 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.
 You should have received a copy of the GNU General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
*/

#include "sensorVL53L0X.h"
#include "../memory/deviceMemory.h"

#include <SuplaDevice.h>
#include <supla/events.h>
#include <supla/storage/config.h>
#include <supla/time.h>

bool SensorVL53L0X::wasFiveSecondPast()
{
    int fiveSecond = 1000 * 5;
    return (this->lastReadTime + fiveSecond < millis());
}

SensorVL53L0X::SensorVL53L0X() : Adafruit_VL53L0X()
{
    this->getChannel()->setType(SUPLA_CHANNELTYPE_DISTANCESENSOR);
    this->getChannel()->setDefault(SUPLA_CHANNELFNC_DEPTHSENSOR);
    this->onInit();
    this->Supla::Sensor::Distance::begin();
}

void SensorVL53L0X::onInit()
{
    // Adafruit_VL53L0X::setVcselPulsePeriod(VL53L0X_VCSEL_PERIOD_FINAL_RANGE, 20);
    // Adafruit_VL53L0X::setDeviceMode(VL53L0X_DEVICEMODE_SINGLE_RANGING);
    // Adafruit_VL53L0X::setMeasurementTimingBudgetMicroSeconds(200000);

    this->isReady = Adafruit_VL53L0X::begin(0x29, true);

    if (Adafruit_VL53L0X::Status != 0)
        this->isReady = false;

    if (this->isReady)
        this->configSensor(VL53L0X_SENSE_HIGH_ACCURACY);
}

void SensorVL53L0X::messure()
{
    if (!this->isReady)
    {
        onInit();
        this->lastDistance = -100;
        return;
    }

    VL53L0X_RangingMeasurementData_t measure;

    this->rangingTest(&measure, false); // pass in 'true' to get debug data printout!

    if (measure.RangeStatus != 4)
    {
        this->lastDistance = ((double)this->tankHeight / 100) - (round((double)measure.RangeMilliMeter / 10) / 100);
        Serial.printf("Distance round(cm): %d", (round((double)measure.RangeMilliMeter / 10) / 100));
    }
    else
    {

        // Serial.println(" out of range ");
        this->lastDistance = -100;
    }
}

void SensorVL53L0X::iterateAlways()
{

    if (!wasFiveSecondPast())
        return;

    if (Supla::Storage::IsConfigStorageAvailable() == 1)
    {
        Supla::Storage::ConfigInstance()->getInt8("tankHeight", &tankHeight);
        Serial.printf("\n\n******** Tank Height %d ##########\n\n", tankHeight);
    }

    double oldDistance = this->lastDistance;
    this->messure();
    // this->lastDistance == 0.4 ? this->lastDistance = 0.20 : this->lastDistance = 0.40;
    if (this->lastDistance < -30 && this->lastDistance != -100)
    {
        this->isReady = false;
        this->lastDistance = -100;
        // this->runAction(Supla::Event::ON_TURN_OFF); // as turn off sensor
        return;
    }

    this->lastReadTime = millis();

    this->getChannel()->setNewValue(this->lastDistance);
    this->runAction(Supla::Event::ON_CHANGE);
}

double SensorVL53L0X::getValue()
{
    return lastDistance;
}
