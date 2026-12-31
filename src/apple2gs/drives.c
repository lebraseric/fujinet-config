/**
 * Disk change detection for Apple IIgs
 */

#include <stdint.h>
#include <types.h>
#include <gsos.h>
#include "drives.h"

#define OS_KIND         (*(volatile uint8_t *)0xE100BCL)
#define OS_KIND_GSOS    0x01
#define BLOCK_DEVICE    0x0080 // DInfo characteristics
#define DEVICE_STATUS   0x0000 // DStatus code

void drives_check(void)
{
  static ResultBuf32 name;
  static DInfoRecGS info;
  static DAccessRecGS status;
  static Word status_word;

  // The desk accessory also opens under ProDOS 8, where GS/OS can't be called
  if (OS_KIND != OS_KIND_GSOS)
    return;

  name.bufSize = sizeof(name);
  info.pCount = 3; // up to characteristics
  info.devName = &name;
  status.pCount = 5;
  status.code = DEVICE_STATUS;
  status.list = (Pointer)&status_word;
  status.requestCount = sizeof(status_word);

  for (info.devNum = 1; ; info.devNum++)
  {
    DInfoGS(&info);
    if (toolerror())
      break; // past the last device
    if (info.characteristics & BLOCK_DEVICE)
    {
      status.devNum = info.devNum;
      DStatusGS(&status); // the driver reports a change when it is called
    }
  }
}
