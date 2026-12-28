## HOW TO INSTALL

The Xcpc emulator is fully autotoolized, so you can build it with the well-known workflow `configure && make && make install`.

### DEPENDENCIES

Under Debian or derivatives (Ubuntu, Mint, ...), please install first these dependencies. On other systems, please install the equivalent packages.

Mandatory dependencies:

```
build-essential
xorg-dev
libgtk-3-dev
libepoxy-dev
```

Optional dependencies:

```
zlib1g-dev
libbz2-dev
libzip-dev
```

Desktop integration dependencies (for `update-desktop-database` and `update-mime-database`):

```
desktop-file-utils
shared-mime-info
```

### GENERATE THE CONFIGURE SCRIPT

Generate the `configure` script if it does not exist. This step is mandatory if you have just cloned the git repository.

First, please ensure you have the following packages installed on your system:

```
autoconf
automake
libtool
autoconf-archive
```

Then you just have to run this command:

```
autoreconf -v -i -f
```

### CONFIGURE THE SOURCES

Run the `configure` script:

```
./configure --prefix={destination-path}
```

Some options of the `configure` script:

  - `--with-gui-toolkit=gtk3`: the only usable toolkit, selected by default (the Gtk+-4.x interface is a stub and `--with-gui-toolkit=gtk4` fails with "gtk4 toolkit was not found").
  - `--enable-xshm` or `--disable-xshm`: the X11 shared memory extension (enabled by default).
  - `--enable-linux-joystick-api` or `--disable-linux-joystick-api`: the Linux joystick support (enabled by default, Linux only).
  - `--disable-miniaudio`, `--disable-libdsk`, `--disable-lib765`: do not use them, the embedded libraries are required and the build fails at link time.

### BUILD THE EMULATOR

Build the emulator:

```
make -j$(nproc)
```

The build also produces the disk image tool `src/utils/xcpc-dsk` (`help`, `dump` and `create` commands), which `make install` does not install: run it from the build tree, for example `./src/utils/xcpc-dsk help`.

### INSTALL THE EMULATOR

Install the emulator:

```
make install
```

### RUN THE EMULATOR

Run the emulator:

```
{destination-path}/bin/xcpc
```

### DESKTOP INTEGRATION

Desktop and MIME type files are provided, so you can copy or symlink these files into the relevant directories. `xcpc.desktop` is the menu entry; `xcpc-ogl.desktop` and `xcpc-x11.desktop` are hidden entries, offered by the file manager to open a `.sna`, `.dsk`, `.dsk.gz` or `.dsk.bz2` file with the OpenGL or the XImage renderer (when Xcpc is already running, the file opens in its window and the renderer does not change): link them the same way if you want them.

For example, in the system directory (as root):

```
ln -sf {destination-path}/share/applications/xcpc.desktop /usr/share/applications/xcpc.desktop
ln -sf {destination-path}/share/mime/packages/x-amstrad-cpc-snapshot.xml /usr/share/mime/packages/x-amstrad-cpc-snapshot.xml
ln -sf {destination-path}/share/mime/packages/x-amstrad-cpc-disk-image.xml /usr/share/mime/packages/x-amstrad-cpc-disk-image.xml
update-desktop-database /usr/share/applications/
update-mime-database /usr/share/mime/
```

For example, in the user directory:

```
mkdir -p ${HOME}/.local/share/applications ${HOME}/.local/share/mime/packages
ln -sf {destination-path}/share/applications/xcpc.desktop ${HOME}/.local/share/applications/xcpc.desktop
ln -sf {destination-path}/share/mime/packages/x-amstrad-cpc-snapshot.xml ${HOME}/.local/share/mime/packages/x-amstrad-cpc-snapshot.xml
ln -sf {destination-path}/share/mime/packages/x-amstrad-cpc-disk-image.xml ${HOME}/.local/share/mime/packages/x-amstrad-cpc-disk-image.xml
update-desktop-database ${HOME}/.local/share/applications/
update-mime-database ${HOME}/.local/share/mime/
```

## HOW TO INSTALL INTO YOUR HOME DIRECTORY

Quick installation instructions:

```
autoreconf -v -i -f
./configure --prefix=${HOME}/Apps/xcpc
make -j$(nproc)
make install
mkdir -p ${HOME}/.local/share/applications ${HOME}/.local/share/mime/packages
ln -sf ${HOME}/Apps/xcpc/share/applications/xcpc.desktop ${HOME}/.local/share/applications/xcpc.desktop
ln -sf ${HOME}/Apps/xcpc/share/mime/packages/x-amstrad-cpc-snapshot.xml ${HOME}/.local/share/mime/packages/x-amstrad-cpc-snapshot.xml
ln -sf ${HOME}/Apps/xcpc/share/mime/packages/x-amstrad-cpc-disk-image.xml ${HOME}/.local/share/mime/packages/x-amstrad-cpc-disk-image.xml
update-desktop-database ${HOME}/.local/share/applications/
update-mime-database ${HOME}/.local/share/mime/
```

You can now run the emulator from your desktop menu `Games > Xcpc emulator`.

