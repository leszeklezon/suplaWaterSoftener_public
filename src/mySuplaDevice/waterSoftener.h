#include <supla/action_handler.h>

class waterSoftenerClass : public Supla::ActionHandler
{
public:
    waterSoftenerClass(int statusledPin);

    void setup();
    void handleAction(int event, int action);
};
