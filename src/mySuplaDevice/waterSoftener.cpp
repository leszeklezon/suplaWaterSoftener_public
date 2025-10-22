#include <Arduino.h>
#include "waterSoftener.h"
#include "./control/setValueRelay.h"
#include "./distanceSensor/sensorVL53L0X.h"
#include "./distanceSensor/sensorMinValueSettings.h"

#include "./notification/deviceNotification.h"
#include "./condition/onLessCond.h"
#include <SuplaDevice.h>
#include <supla/device/status_led.h>
#include <supla/control/internal_pin_output.h>
#include <supla/control/virtual_relay.h>
#include <supla/control/button.h>
#include <supla/events.h>

#ifndef BUTTON_CFG_RELAY_GPIO
#define BUTTON_CFG_RELAY_GPIO 12 // d06
// d05
#endif
//#define VL_POWER_PIN 14

enum Actions
{
    ACTION_LOW_SALT = 199,
    //VL_POWER_OFF = 200,
    UPDATE_MIN_VAL = 254
};

// kanały
SetValueRelay *setValueRelay;
//Supla::Control::InternalPinOutput *VL53L0XPowerRelay = new Supla::Control::InternalPinOutput(VL_POWER_PIN, true);

SensorVL53L0X *sensorVL53L0X;
SensorMinValueSettings *sensorMinValueSettings;
MyDeviceNotification *devNotification;
OnLessCond *myOnLess;
Supla::Device::StatusLed *statusLed;

// global
int fiveSecond = 1000 * 5;
int lastRead = 0;

void setvalueCalbackFnk(double updateBy)
{
    sensorMinValueSettings->updateValueBy(updateBy);
}

waterSoftenerClass::waterSoftenerClass(int statusledPin)
{
    statusLed = new Supla::Device::StatusLed(statusledPin, true);
}

void waterSoftenerClass::setup()
{
    statusLed->setMode(Supla::LedMode::LED_ON_WHEN_CONNECTED);
    statusLed->begin();

   // VL53L0XPowerRelay->setDefaultStateOn();
   // VL53L0XPowerRelay->onInit();

    devNotification = new MyDeviceNotification();
    devNotification->RegisterNotification(-1);

    sensorVL53L0X = new SensorVL53L0X();
    setValueRelay = new SetValueRelay(0.05, *setvalueCalbackFnk, 33);

    sensorMinValueSettings = new SensorMinValueSettings(0.35);

    myOnLess = new OnLessCond(sensorMinValueSettings->getValue(), sensorVL53L0X);

    sensorMinValueSettings->addAction(Actions::UPDATE_MIN_VAL, this, Supla::Event::ON_CHANGE);
    sensorVL53L0X->addAction(Actions::ACTION_LOW_SALT, *devNotification, myOnLess);
    //sensorVL53L0X->addAction(Actions::VL_POWER_OFF, this, Supla::Event::ON_TURN_OFF);

    auto buttonCfgRelay =
        new Supla::Control::Button(BUTTON_CFG_RELAY_GPIO, true, true);
    buttonCfgRelay->configureAsConfigButton(&SuplaDevice);
}

void waterSoftenerClass::handleAction(int event, int action)
{

    if (action == Actions::UPDATE_MIN_VAL)
    {
        Serial.printf("\n Zmiana min_val %f \n", sensorMinValueSettings->getValue());

        myOnLess->updateThreshold(sensorMinValueSettings->getValue());
    }

    /*if (action == Actions::VL_POWER_OFF)
    {
        if (event == Supla::Event::ON_TURN_OFF)
        {
            VL53L0XPowerRelay->turnOff(500);
        }
    }*/
};
