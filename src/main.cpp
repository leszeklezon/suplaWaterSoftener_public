#include <Arduino.h>
#include <./mySuplaDevice/waterSoftener.h>
#include <./mySuplaDevice/html/tankParams.h>
#include <./ota/deviceOTA.h>

#include <SuplaDevice.h>
#include <supla/clock/clock.h>
#include <supla/network/network.h>
#include <supla/network/esp_wifi.h>
#include <supla/network/esp_web_server.h>
#include <supla/network/html/device_info.h>
#include <supla/network/html/protocol_parameters.h>
#include <supla/network/html/wifi_parameters.h>
#include <supla/storage/littlefs_config.h>
#include <supla/storage/eeprom.h>
#include <supla/device/supla_ca_cert.h>
#include <ESP8266mDNS.h>
#include "config/config.h"

#ifndef DEV_VERSION
#define DEV_VESRION "1.0.0"
#endif

Supla::ESPWifi wifi;
Supla::EspWebServer suplaServer;
Supla::Eeprom eeprom;
Supla::LittleFsConfig configSupla;
Supla::Html::WifiParameters htmlWifi;
Supla::Html::ProtocolParameters htmlProto;
// html params
TankParams tankParams;

bool MDNSConfigured = false;
bool MDNSService = false;
void sendWaterSoftenerPageNoSave();
void sendWaterSoftenerPage(bool dataSaved);
void handleWaterSoftenerPost();
void MDNSLoop();

waterSoftenerClass *waterSoftener;

void setup()
{

  const char devVERSION[6] = DEV_VERSION;
  Serial.begin(115200);
  delay(500);

  waterSoftener = new waterSoftenerClass(LED_PIN);
  waterSoftener->setup();

  SuplaDevice.setName(BUILD_DEVICE_ID);
  SuplaDevice.setSwVersion(devVERSION);

  // w standardowej stronie trybu config na ESP sekcja device info
  // jest wymagana aby działalo dodawanie z apki android
  // dodaje zatem dane do sekcji do stronki ESP wyświetlanej w trybie config
  new Supla::Html::DeviceInfo(&SuplaDevice);

  SuplaDevice.addClock(new Supla::Clock);

  // configure defualt Supla CA certificate
  SuplaDevice.setSuplaCACert(suplaCACert);
  SuplaDevice.setSupla3rdPartyCACert(supla3rdCACert);

  SuplaDevice.begin();
  suplaServer.getServerPtr()->on("/set", HTTP_GET, sendWaterSoftenerPageNoSave);
  suplaServer.getServerPtr()->on("/set", HTTP_POST, handleWaterSoftenerPost);
}

void loop()
{

  if (SuplaDevice.getCurrentStatus() == STATUS_CONFIG_MODE)
    // niestety supladevice ustawia nazwe AP WIFI po swojemu a aby działało
    // dodawanie z apki WIFI AP musi mieć określoną nazwę...
    WiFi.softAP("SUPLA-AAFF", "", 7);

  MDNSLoop();
  OTALoop(suplaServer.getServerPtr());
  if (!isOTAInProgress)
    SuplaDevice.iterate();
}

void sendWaterSoftenerPage(bool dataSaved = false)
{
  Supla::EspSender sender(suplaServer.getServerPtr());
  auto web = suplaServer.Instance()->htmlGenerator;
  web->sendHeaderBegin(&sender);
  web->sendHeader(&sender);
  web->sendHeaderEnd(&sender);
  web->sendBodyBegin(&sender);
  if (dataSaved)
  {
    web->sendDataSaved(&sender);
  }
  sender.send("<div class=\"wrapper\"> <div class=\"content\">", -1);
  web->sendLogo(&sender);
  sender.send("&nbsp <h3>WaterSoftener v.", -1);

  const char *version = DEV_VERSION;
  sender.send(version, -1);
  sender.send("</h3> &nbsp &nbsp", -1);
  web->sendBetaForm(&sender);
  sender.send("</div>", -1); // .form end
  sender.send("</div>", -1); // .content end
  sender.send("</div>", -1); // .wrapper end
  web->sendBodyEnd(&sender);
}

void sendWaterSoftenerPageNoSave()
{
  sendWaterSoftenerPage(false);
}

void handleWaterSoftenerPost()
{
  suplaServer.handlePost();
  // Serial.println("Zapisano, odśieżam stronę...");
  sendWaterSoftenerPage(true);
}

void MDNSLoop()
{
  if (SuplaDevice.getCurrentStatus() == STATUS_REGISTERED_AND_READY)
    if (WiFi.status() == WL_CONNECTED)
    {
      suplaServer.Instance()->start();
      if (!MDNSConfigured)
        MDNSConfigured = MDNS.begin("watersoftener");
      else
      {
        if (!MDNSService)
        {
          MDNSService = MDNS.addService("http", "tcp", 80);
        };
        MDNS.update();
      }
    }
}