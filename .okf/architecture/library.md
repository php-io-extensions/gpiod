---
type: Architecture
title: Library
description: libgpiod 2.2.5 is compiled in because distributions ship two incompatible APIs.
resource: lib/libgpiod/
tags: [gpiod, libgpiod, vendor, visibility]
status: draft
generated: { by: claude-opus/5.5, at: 2026-12-14T22:32:26-05:00 }
sources:
  - id: src
    resource: lib/libgpiod/
    title: lib/libgpiod/
---

# Why it is compiled in

Debian trixie ships libgpiod 2.2.1. Ubuntu 24.04, which Jetson Linux R39 is built on, ships 1.6.3, whose API is different. Linking the system's library would leave those machines out.

# What is upstream's

The eleven C files `lib/Makefile.am` compiles and their two headers, with `include/gpiod.h`, from the 2.2.5 release, unmodified. 2.2.1 and 2.2.5 declare the same API; 2.2.5 fixes the library, for example `gpiod_line_config_add_line_settings()` refusing a line a full config already holds. `config.h` is ours and is included ahead of every file by a compiler flag.[^src]

# Symbols

`gpiod.map` is a linker version script that exports `get_module` and nothing else. PHP loads modules with `RTLD_GLOBAL`, so without it a system libgpiod 1.6 loaded by anything else in the process would meet this one's symbols.

[^src]: libgpiod
