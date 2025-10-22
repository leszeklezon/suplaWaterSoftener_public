#include "deviceMemory.h"
#include "EEPROM.h"

DeviceMemory::DeviceMemory(int devStartAdr)
{
    this->devStartAdr = devStartAdr;
};

void DeviceMemory::save(int adr, double data)
{
    EEPROM.begin(512);
    EEPROM.put(devStartAdr + adr, data);
    EEPROM.end();
};

double DeviceMemory::read(int adr)
{
    double data;
    EEPROM.begin(512);
    EEPROM.get(devStartAdr + adr, data);
    EEPROM.end();

    return data;
};
