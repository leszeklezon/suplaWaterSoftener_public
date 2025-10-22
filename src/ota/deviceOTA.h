
#include <Arduino.h>
#include <SuplaDevice.h>
#include <ElegantOTA.h>

unsigned long ota_progress_millis = 0;
bool isOTAInProgress = false;
void onOTAStart()
{
    // Log when OTA has started
    Serial.println("OTA update started!");
    // <Add your own code here>
    isOTAInProgress = true;
}

void onOTAProgress(size_t current, size_t final)
{
    // Log every 1 second
    if (millis() - ota_progress_millis > 1000)
    {
        ota_progress_millis = millis();
        Serial.printf("OTA Progress Current: %u bytes, Final: %u bytes\n", current, final);
    }
}

void onOTAEnd(bool success)
{
    // Log when OTA has finished
    if (success)
    {
        Serial.println("OTA update finished successfully!");
    }
    else
    {
        Serial.println("There was an error during OTA update!");
    }
    isOTAInProgress = false;
}

bool isOTAReady = false;
void OTALoop(ESP8266WebServer *server)
{
    if (WiFi.status() == WL_CONNECTED)
    {
        if (!isOTAReady)
        {
            ElegantOTA.begin(server, "admin", "salt"); // Start ElegantOTA
                                                       // ElegantOTA callbacks
            ElegantOTA.onStart(onOTAStart);
            ElegantOTA.onProgress(onOTAProgress);
            ElegantOTA.onEnd(onOTAEnd);
            isOTAReady = true;
        }
        ElegantOTA.loop();
    }
}
