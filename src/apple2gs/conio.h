#ifndef CONIO_H
#define CONIO_H

/* The shared headers include cc65's <conio.h>; ORCA/C finds this one instead */
#include <fujinet-fuji.h>
#include "coniogs.h"

#define CH_ESC 0x1B

/* Leaving CONFIG goes back to GS/OS, not to a reboot, so the next cold boot
   must still find the CONFIG disk */
#undef fuji_set_boot_config
#define fuji_set_boot_config(toggle)

#endif /* CONIO_H */
