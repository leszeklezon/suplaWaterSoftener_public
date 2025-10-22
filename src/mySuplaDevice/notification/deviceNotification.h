#ifndef NOTIFICATION_WSOFT_H_
#define NOTIFICATION_WSOFT_H_
#include <supla/action_handler.h>
#include <supla/device/notifications.h>

class MyDeviceNotification : public Supla::Notification, public Supla::ActionHandler
{
public:
  MyDeviceNotification();
  void handleAction(int event, int action);

private:
  int lastNotificationWeekDay = -1;
  bool isTimeForNotification();
};
#endif