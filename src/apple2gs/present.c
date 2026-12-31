/**
 * FujiNet detection for Apple IIgs
 */

#include <stdint.h>
#include "coniogs.h"
#include "present.h"

extern uint8_t sp_get_fuji_id(void);

bool fujinet_present(void)
{
  if (sp_get_fuji_id())
    return true;

  clrscr();
  cputsxy(0, 10, "No FujiNet found.");
  cputsxy(0, 12, "Press any key to exit.");
  cgetc();
  return false;
}
