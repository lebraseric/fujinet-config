#include "../system.h"
#include "sp.h"
#include "../globals.h"
#include <string.h>
#ifdef __ORCAC__
#include <stdlib.h>
#include <texttool.h>
#include <coniogs.h>
#include <drives.h>
#else
#include <conio.h>
#include <apple2.h>
#include <peekpoke.h>
#include <6502.h>
#endif

uint8_t system_create_type;
/* Big enough to double as system_create_new()'s NewDisk; nothing else is using it then */
char response[sizeof(NewDisk)];

// From FujiNet Lib
#ifdef __ORCAC__
extern void sp_done(void);
#else
extern uint8_t sp_is_init;
extern uint8_t sp_dispatch_address[2];
#endif

#ifdef __ORCAC__
/* A slot that failed to mount keeps its file name but has lost its host */
static void report_failed_mounts(void)
{
  uint8_t i;
  bool failed = false;

  for (i = 0; i < FUJI_MAX_DISKS; i++)
    if (deviceSlots[i].file[0] && deviceSlots[i].hostSlot == 0xFF)
    {
      cprintf("\r\nCOULD NOT MOUNT DRIVE %d", i + 1);
      deviceSlots[i].file[0] = 0;
      failed = true;
    }

  if (failed)
  {
    cputs("\r\n\r\nPress any key to exit.");
    cgetc();
  }
}
#endif /* __ORCAC__ */

void system_boot(void)
{
#ifdef __ORCAC__
  report_failed_mounts();
  sp_done();
  drives_check(); // the disks just mounted
#ifndef BUILD_A2CDA
  WriteChar(0x8c);  // Clear screen
  WriteChar(0x92);  // Set 80 col
  WriteChar(0x86);  // Cursor on
  TextShutDown();
  exit(0);
#endif /* BUILD_A2CDA */

#else /* ! __ORCAC__ */
  char ostype;
  int i;

  ostype = get_ostype() & 0xF0;
  //clrscr();
  cputs("\r\nRestarting...");

  // Wait for fujinet disk ii states to be ready
  for (i = 0; i < 2000; i++)
    {
      if (i % 250 == 0)
        {
          cputc('.');
        }
    }

  if (ostype == APPLE_IIIEM)
    {
      asm("STA $C082");  // disable language card (Titan3+2)
      asm("LDA #$77");   // enable A3 primary rom
      asm("STA $FFDF");
      asm("JMP $F4EE");  // jmp to A3 reset entry
    }
  else
    {
      POKE(0xC00E,0); // CLRALTCHAR

      if (sp_is_init)
        {
          struct regs r;

          cprintf(" from slot %d", sp_dispatch_address[1] & 0x07);

          r.pc = sp_dispatch_address[1] << 8;  // $Cn00
          _sys(&r);  // No return
        }
      // Massive brute force hack that takes advantage of MMU quirk. Thank you xot.

      // Make the simulated 6502 RESET result in a cold start.
      // INC $03F4
      POKE(0x100,0xEE);
      POKE(0x101,0xF4);
      POKE(0x102,0x03);

      // Make sure to not get disturbed.
      // SEI
      POKE(0x103,0x78);

      // Disable Language Card (which is enabled for all cc65 programs).
      // LDA $C082
      POKE(0x104,0xAD);
      POKE(0x105,0x82);
      POKE(0x106,0xC0);

      // Simulate a 6502 RESET, additionally do it from the stack page to make the MMU
      // see the 6502 memory access pattern which is characteristic for a 6502 RESET.
      // JMP ($FFFC)
      POKE(0x107,0x6C);
      POKE(0x108,0xFC);
      POKE(0x109,0xFF);

      asm("JMP $0100");
    }
#endif /* __ORCAC__ */
}

bool system_create_new(uint8_t selected_host_slot, uint8_t selected_device_slot,
                       unsigned long selected_size, const char *path)
{
  NewDisk *nd = (NewDisk *)response;

  memset(nd, 0, sizeof(NewDisk));
  nd->createType = system_create_type;
  nd->deviceSlot = selected_device_slot;
  nd->hostSlot = selected_host_slot;
  nd->numBlocks = selected_size;
  strcpy(nd->filename, path);
#ifdef __ORCAC__
  if (!fuji_create_new(nd))
    return false;
  // The slot's old image is still mounted. This also empties the slot, which
  // the caller fills in next.
  fuji_unmount_disk_image(selected_device_slot);
  return true;
#else
  return fuji_create_new(nd);
#endif
}

void system_list_devs(void)
{
    sp_list_devs();
    state = HOSTS_AND_DEVICES;
}

