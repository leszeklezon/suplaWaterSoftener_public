#ifndef DEV_MEMORY_H_
#define DEV_MEMORY_H_

#include "memoryCFG.h"

class DeviceMemory
{
public:
  DeviceMemory(int devStartAdr = 200);
  void save(int adr, double data);
  double read(int adr);

private:
  int devStartAdr;
};

#endif