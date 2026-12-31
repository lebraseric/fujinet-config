# CONFIG for the Apple IIgs under GS/OS

Two programs, built with ORCA/C from the screens in `src/apple2/`:

- `apple2gs`: `CONFIG`, an ORCA shell utility (file type EXE).
- `apple2cda`: `FUJI.DA`, a classic desk accessory (file type CDA), to mount and unmount images
  without leaving the running program.

Neither replaces the Apple II CONFIG that the FujiNet boots. Leaving them returns to GS/OS, so there
is no lobby key, and Disk II drives are not shown.

## Building

You need [Golden Gate](https://goldengate.gitlab.io/) with ORCA/C and ORCA/M, and a fujinet-lib
built for `apple2gs`:

```sh
make FUJINET_LIB=<fujinet-lib checkout> apple2cda/r2r apple2gs/r2r
```

Each program lands in `r2r/<platform>/config`, and on a 140K ProDOS disk, `config.po`, beside it.
The disk needs AppleCommander: `ac`, or its jar in `dist.apple2/`.

## Installing

- Copy `FUJI.DA` to `System/Desk.Accs` on the startup disk and restart. Open it with
  Apple-Control-Escape.
- Copy `CONFIG` to the ORCA `Utilities` folder (prefix 17), and add this line to `15:SYSCMND`:
  `CONFIG       U             configure FujiNet`
