#ifndef CONTROL_SETMIN_WSOFT_H_
#define CONTROL_SETMIN_WSOFT_H_

#include <supla/control/virtual_relay.h>

class SetValueRelay : public Supla::Control::VirtualRelay
{
public:
    SetValueRelay(double updateStep, void (*updateFunction)(double), _supla_int_t functions);

    void onInit();
    void turnOn(_supla_int_t duration);
    void turnOff(_supla_int_t duration);
    bool isOn();
    int handleNewValueFromServer(TSD_SuplaChannelNewValue *newValue);

protected:
    bool state = false;
    double updateStep = 0;
    void (*updateFunctionClb)(double);
};
#endif