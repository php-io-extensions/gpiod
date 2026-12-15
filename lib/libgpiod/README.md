# libgpiod 2.2.5

Unmodified library sources from the [2.2.5 release](https://mirrors.edge.kernel.org/pub/software/libs/libgpiod/libgpiod-2.2.5.tar.xz), sha256 `0df1bb2be89d9091a167b9f702f8f31d89863e8d84997aad09ee4aba12fe78c5`: `include/gpiod.h` and everything the library's own `Makefile.am` compiles from `lib/`. The tools, the D-Bus daemon, the C++, Python, Rust and GLib bindings and the tests are not here.

`config.h` is ours: the two lines upstream's configure would have written.

The library is LGPL-2.1-or-later. `lib/uapi/gpio.h` is the kernel's header, GPL-2.0-only with the Linux syscall note. The texts are in `LICENSES/`.

These files are compiled into ext-gpiod and their symbols stay inside it (`gpiod.map` at the package root), so a libgpiod installed on the machine, of any version, is neither used nor disturbed.
