/**
 * Desk accessory entry, called by CDAentry each time the user opens it
 */

#include "globals.h"
#include "screen.h"
#include "system.h"
#include "present.h"

int main(void);

void CDAmain(void)
{
  /* The CDA stays in memory, so these still hold what the last opening left */
  quick_boot = false;
  copy_mode = false;
  create = false;
  backToFiles = false;
  backFromCopy = false;
  selected_host_slot = 0;
  selected_device_slot = 0;

  screen_init();
  if (fujinet_present())
    main();
  else
    system_boot();
}
