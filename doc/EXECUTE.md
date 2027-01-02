## HOW TO EXECUTE

### COMMAND-LINE OPTIONS

```
Usage: xcpc [toolkit-options] [xcpc-options] [files...]

Help options:
    --help                      display this help and exit
    --version                   display the version and exit

Emulation options:
    --company={value}           Isp, Triumph, Saisho, Solavox, Awa, Schneider, Orion, Amstrad
    --machine={value}           cpc464, cpc664, cpc6128
    --monitor={value}           color, green, gray, ctm640, ctm644, gt64, gt65, cm14, mm12
    --refresh={value}           50Hz, 60Hz
    --keyboard={value}          english, french, german, spanish, danish
    --memory={value}            64kb, 128kb, 192kb, 256kb, 320kb, 384kb, 448kb, 512kb
    --renderer={value}          default, ximage, opengl
    --sysrom={filename}         32Kb system rom
    --rom000={filename}         16Kb expansion rom #00
    --rom001={filename}         16Kb expansion rom #01
    --rom002={filename}         16Kb expansion rom #02
    --rom003={filename}         16Kb expansion rom #03
    --rom004={filename}         16Kb expansion rom #04
    --rom005={filename}         16Kb expansion rom #05
    --rom006={filename}         16Kb expansion rom #06
    --rom007={filename}         16Kb expansion rom #07
    --rom008={filename}         16Kb expansion rom #08
    --rom009={filename}         16Kb expansion rom #09
    --rom010={filename}         16Kb expansion rom #10
    --rom011={filename}         16Kb expansion rom #11
    --rom012={filename}         16Kb expansion rom #12
    --rom013={filename}         16Kb expansion rom #13
    --rom014={filename}         16Kb expansion rom #14
    --rom015={filename}         16Kb expansion rom #15
    --drive0={filename}         drive0 disk image
    --drive1={filename}         drive1 disk image
    --snapshot={filename}       initial snapshot

Misc. options:
    --speedup={factor}          speeds up emulation by an integer factor
    --xshm                      use the XShm extension
    --no-xshm                   don't use the XShm extension
    --crt-emulation             simulate crt monitor
    --no-crt-emulation          don't simulate crt monitor

Debug options:
    --quiet                     set the loglevel to quiet mode
    --trace                     set the loglevel to trace mode
    --debug                     set the loglevel to debug mode

```

Note: `--memory` is accepted but currently ignored: the memory size follows `--machine` (64Kb for the `cpc464` and the `cpc664`, 128Kb for the `cpc6128`).

Note: `--keyboard=french` maps your keys to the AZERTY keyboard of a French CPC, which needs the French firmware: use it with `--sysrom=cpc6128fr.rom` (the only French firmware provided, for the `cpc6128`), otherwise the English firmware types `q` for `a`. `german`, `spanish` and `danish` are accepted but behave as `english`.

Note: rom slot 7 holds the AMSDOS rom (`amsdos.rom`), so `--rom007` replaces it and the disk commands of AMSDOS are then not available.

Without options, Xcpc emulates an Amstrad `cpc6128` with a `color` monitor at `50Hz` and an `english` keyboard, runs at normal speed (`--speedup` accepts an integer from 1 to 100, other values are clamped) and uses the XShm extension. `--renderer` and `--crt-emulation` default to the choice made in the menus during the previous session, stored in `xcpc.conf` (OpenGL with CRT emulation on the first run); a command-line option always takes priority over this file. `xcpc.conf` (in `$XDG_CONFIG_HOME/xcpc/`) also keeps the volume, the settings of `Video > Settings...` and the joystick emulation chosen in the `Input` menu or with `Home` and `End`; it is rewritten at the end of each session.

Note: the OpenGL renderer needs OpenGL 3.3. When it is not available, Xcpc uses the XImage renderer whatever `--renderer` or `xcpc.conf` says, and the `OpenGL` entry of the `Video > Renderer` menu is greyed out. The CRT emulation is done by the OpenGL renderer only: with XImage, `--crt-emulation` has no effect.

The files given on the command line are opened as if they had been dropped on the window (see [DRAG'N DROP](#dragn-drop)).

Note: only one Xcpc runs per session. When Xcpc is already running, a new `xcpc {files...}` opens the files in the running window (a disk image goes to its drive A) and exits: the options of the new command line are not applied.

Note: `--help` and `--version` exit with status 1, as does an unknown option (an option value is always given with `=`, as in `--machine=cpc464`). Even with `--help` or `--version`, Xcpc first creates the directory `$XDG_CONFIG_HOME/xcpc/`, opens the audio device and loads the roms.

Note: an unsupported value of `--company`, `--machine`, `--monitor`, `--refresh`, `--keyboard` or `--renderer` (applied in this order) is logged (`error while initializing machine: unsupported machine type`, ...) and stops the configuration: the options of this list that follow it, `--speedup`, `--xshm`, `--crt-emulation`, the roms (the firmware too, after an unsupported `--company` or `--machine`), the snapshot and the disks are not applied.

### ENVIRONMENT VARIABLES

#### Loglevel

The default loglevel is 3 (print); it is overridden with the `--quiet`, `--trace`, `--debug` options.

You can also set the default loglevel with the `XCPC_LOGLEVEL` variable:

```
export XCPC_LOGLEVEL={xcpc-loglevel}
```

The available loglevel values are:

```
0 = quiet
1 = error
2 = alert
3 = print
4 = trace
5 = debug
```

#### Runtime

When Xcpc is run in portable mode or installed in a location other than that configured during compilation, you must tell the emulator where to find some resources such as the logo and the original ROMs (firmware and base).

You can set some environment variables to fix some paths:

  - `XCPC_BINDIR`: optional, not currently used
  - `XCPC_LIBDIR`: optional, not currently used
  - `XCPC_DATDIR`: mandatory, specifies the directory containing `pixmaps/xcpc.png` (the emulator logo)
  - `XCPC_DOCDIR`: optional, not currently used
  - `XCPC_RESDIR`: optional, not currently used
  - `XCPC_ROMDIR`: mandatory, specifies the path where to find the firmware and basic roms; a file name given to `--sysrom` or `--rom000`..`--rom015` that does not start with `.` or `/` is also looked up in this directory (use `./{filename}` or an absolute path for a rom of the current directory)
  - `XCPC_DSKDIR`: optional, not currently used
  - `XCPC_SNADIR`: optional, not currently used

```
export XCPC_DATDIR="{path-to-dat-directory}"
export XCPC_ROMDIR="{path-to-rom-directory}"
```

#### Joysticks

You can select the joysticks if not correctly handled by default.

  - `XCPC_JOYSTICK0`: the path to the joystick0 device (defaults to `/dev/input/js0` on Linux)
  - `XCPC_JOYSTICK1`: the path to the joystick1 device (defaults to `/dev/input/js1` on Linux)

Example:

```
export XCPC_JOYSTICK0="{path-to-joystick0}"
export XCPC_JOYSTICK1="{path-to-joystick1}"
```

#### Audio

You can adjust audio parameters if they are not good by default.

  - `XCPC_AUDIO_CHANNELS`: the channel count, `1` for mono, `2` for stereo, `4` for surround 4.0
  - `XCPC_AUDIO_SAMPLERATE`: the sample rate, for example `11025`, `22050`, `44100`, `48000`
  - `XCPC_AUDIO_PERIODSIZEINMILLISECONDS`: the audio period size in milliseconds

When a variable is not set, the default of the audio device is used. A channel count other than `1`, `2` or `4` gives no sound, including the default layout of a 5.1 or 7.1 device: set `XCPC_AUDIO_CHANNELS` to `2` in that case. A channel count above `254` (or negative) is ignored with a warning, and the default of the audio device is used.

Example for low-end hardware:

```
export XCPC_AUDIO_CHANNELS="1"
export XCPC_AUDIO_SAMPLERATE="11025"
```

Example for high-end hardware:

```
export XCPC_AUDIO_CHANNELS="2"
export XCPC_AUDIO_SAMPLERATE="48000"
```

#### Other variables

Xcpc also reads these variables, which are not specific to it:

  - `XDG_CONFIG_HOME`: the directory of the settings file `{directory}/xcpc/xcpc.conf` (defaults to `~/.config`)
  - `APPDIR`: the AppImage mount point; when set, it is prepended to the default paths of the `XCPC_*DIR` variables
  - `GDK_BACKEND`: forced to `x11` by Xcpc at startup (so a Wayland session runs it through XWayland)
  - `GDK_GL`: set to `software-draw-surface` by Xcpc at startup when it is not already set, to avoid a flickering of the menus and of the status bar with the OpenGL renderer

### HOTKEYS

Some Hotkeys/shortcuts are available:

  - `F1` for help.
  - `F2` for loading snapshots.
  - `F3` for saving snapshots.
  - `F5` for resetting the emulator.
  - `F6` for inserting disk into drive A.
  - `F7` for removing disk from drive A.
  - `F8` for inserting disk into drive B.
  - `F9` for removing disk from drive B.
  - `Pause` for pausing the emulator (`Controls > Play` or the play button resumes it).

### KEYBOARD

`Left Shift`, `Left Control` and `Left Alt` are the `SHIFT`, `CONTROL` and `COPY` keys of the emulated machine. The right modifiers (`Right Shift`, `Right Control`, `AltGr`, ...) are not sent to it: use them to type the characters that need a modifier on your keyboard (e.g. `@` with `AltGr` on an `AZERTY` keyboard), which Xcpc then types on the emulated keyboard.

Note: the French firmware draws some characters as the accented letters of the French keyboard: `@` as `à`, `\` as `ç`, `{` as `é`, `|` as `ù` and `}` as `è`. Only the drawing changes, not the character code: `PRINT ASC("@")` still displays `64`, and an RSX command typed with `|` appears with `ù`. The `£` character can be displayed with `PRINT CHR$(163)`, but no key of the French firmware types it.

If you don't have a joystick or if joystick support is not available at compilation time, a joystick emulator is provided:

  - `Home` or `End` for toggling the joystick emulation, or `Input > Joystick emulation > Enable` (or `Disable`). The choice is remembered in `xcpc.conf` for the next sessions. The `JOYEMU` indicator of the status bar is lit on a green background while it is enabled, and dimmed otherwise.
  - `Cursor Up` for moving the joystick up.
  - `Cursor Down` for moving the joystick down.
  - `Cursor Left` for moving the joystick left.
  - `Cursor Right` for moving the joystick right.
  - `Left Control` for Fire 1.
  - `Left Alt` for Fire 2.

The numeric keypad also acts as a joystick when `Num Lock` is off: `8`, `2`, `4`, `6` for the directions, `0` (`Insert`) for Fire 1 and `.` (`Delete`) for Fire 2.

### JOYSTICK

Joystick support is available under Linux:

  - Up to two physical joysticks can be used.
  - Joysticks are opened at startup; a joystick plugged later is opened with `Input > Joystick 0 > Connect` (or `Joystick 1`).
  - Joysticks are tied by default to `/dev/input/js0` and `/dev/input/js1`.
  - You can set the `XCPC_JOYSTICK0` environment variable to specify the first joystick device.
  - You can set the `XCPC_JOYSTICK1` environment variable to specify the second joystick device.

### DRAG'N DROP

Xcpc supports drag'n drop, so you can use your file manager to load snapshots and/or disk images.

The supported extensions are:

  - `.sna` for loading snapshots
  - `.dsk` for loading raw disk images
  - `.dsk.gz` for loading compressed disk images with the zlib algorithm (requires zlib).
  - `.dsk.bz2` for loading compressed disk images with the bz2 algorithm (requires libbz2).
  - `.zip` for loading disk images packed in a zip archive (requires libzip).

Every disk image goes to drive A (use `--drive1` or `F8` for drive B).

Note: Disk images are opened read-write: whatever the emulated machine writes, including a FORMAT, is saved into the file given to `--drive0` or `--drive1`, inserted from the menu or dropped on the window (a `.dsk` is modified in place, a `.dsk.gz` is rewritten when the image is closed). Always work on a copy of your disk images: a copy-protected program whose check fails may reformat the whole disk.

Note: `.dsk.bz2` images and files that are not writable are opened read-only. A zip archive is opened read-only and the alphabetically-first `.dsk` member is loaded automatically; writes back to the archive are not supported (extract the disk first if you need to save changes).

Note: to exchange files between a disk image and your computer, use a dedicated tool such as [cpmtools](https://www.moria.de/~michael/cpmtools/) and refer to its documentation. Remove the disk from the emulator first.

