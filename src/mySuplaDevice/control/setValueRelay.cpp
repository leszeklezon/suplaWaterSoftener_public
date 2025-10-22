#include "setValueRelay.h"

SetValueRelay::SetValueRelay(double updateStep, void (*updateFunction)(double), _supla_int_t functions = (0xFF ^ SUPLA_BIT_FUNC_CONTROLLINGTHEROLLERSHUTTER))
{
    this->updateStep = updateStep;
    this->updateFunctionClb = updateFunction;

    this->getChannel()->setType(SUPLA_CHANNELTYPE_RELAY);
    this->getChannel()->setDefault(SUPLA_CHANNELFNC_POWERSWITCH);
    this->setDefaultStateRestore();
    this->disableChannelState();
    this->begin();
};

void SetValueRelay::onInit(){};
void SetValueRelay::turnOn(_supla_int_t duration = 0) { this->state = true; };
void SetValueRelay::turnOff(_supla_int_t duration = 0) { this->state = false; };
bool SetValueRelay::isOn()
{
    return state;
};
int SetValueRelay::handleNewValueFromServer(TSD_SuplaChannelNewValue *newValue)
{
    int result = -1;
    if (newValue->value[0] == 1)
    {
        // Serial.printf("$$$$$$$$$$$$$$$$$$$$$$  Podbicie wartości   $$$$$$$$$$$$$$$$$$$$$$$$$$");
        this->updateFunctionClb(this->updateStep);
        result = 1;
    }
    else if (newValue->value[0] == 0)
    {
        this->updateFunctionClb(this->updateStep * (-1));
        result = 1;
    }

    // channel.setNewValue(true);

    return result;
};
