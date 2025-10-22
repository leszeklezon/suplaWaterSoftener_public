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
#ifndef SENSOR_VL53LOX_WSOFT_H_
#define SENSOR_VL53LOX_WSOFT_H_

#include <Adafruit_VL53L0X.h>
#include "supla/sensor/distance.h"

class SensorVL53L0X : public Adafruit_VL53L0X, public Supla::Sensor::Distance
{
public:
    SensorVL53L0X();
    void onInit();
    void messure();
    void iterateAlways();
    double getValue();
    void start();
    void handleAction(int event, int action);

protected:
    bool wasFiveSecondPast();
    double lastDistance = -100;
    bool isReady = false;
    int8_t tankHeight = 100;
};
#endif