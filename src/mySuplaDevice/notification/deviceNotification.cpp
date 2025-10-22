#include <Arduino.h>
#include <SuplaDevice.h>
#include "deviceNotification.h"

MyDeviceNotification::MyDeviceNotification(){};

bool MyDeviceNotification::isTimeForNotification()
{
    int dayOfWeek = -1;
    int currentHour;

    dayOfWeek = SuplaDevice.getClock()->getDayOfWeek();
    currentHour = SuplaDevice.getClock()->getHour();

    Serial.printf("\n ---Dzis  Dzien / godzina : %d / %d ---\n", dayOfWeek, currentHour);
    Serial.printf("Ostatnio wysłane: Dzien = %d \n", this->lastNotificationWeekDay);

    if ((this->lastNotificationWeekDay == dayOfWeek) || ((8 > currentHour) || (currentHour >= 21)))
        return false;

    return true;
}

void MyDeviceNotification::handleAction(int event, int action)
{

    if (SuplaDevice.getCurrentStatus() != STATUS_REGISTERED_AND_READY)
        return;

    if (!isTimeForNotification())
        return;

    this->Send(-1, "Zmiękczacz", "Niski poziom soli! Uzupełnij");
    this->lastNotificationWeekDay = SuplaDevice.getClock()->getDayOfWeek();
};
