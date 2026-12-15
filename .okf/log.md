# Log

## 2026-12-14

* Bundle created with ext-gpiod 0.11.0: libgpiod 2.2.5 compiled in, 96 of 96 functions and 26 of 26 constants. [functions](api/functions.md), [handles](architecture/handles.md), [library](architecture/library.md), [build](runbooks/build.md).
* Built without a warning from `src/` or `lib/` on PHP 8.4: x86_64 Ubuntu 24.04 (kernel 7.0) NTS and ZTS, Pi 5 (kernel 6.18) ZTS and NTS, Jetson Orin (Jetson Linux R39) ZTS; on the Pi also with `-std=gnu23`.
* x86_64, on gpio-sim: 90 passed, 5 skipped (the probes and the real line), NTS and ZTS; the probe build 93 passed. Pi 5, GPIO17 as the real line: 36 passed, 59 skipped for want of gpio-sim. Jetson: 34 passed, 61 skipped.
* **Out-arrays** are `?array &$name`, so a variable holding anything but an array or null is a `TypeError`. `config.m4` names the bundled headers through `$ext_srcdir`.
* Rebuilt and rerun after that: x86_64 NTS and ZTS 91 passed, 5 skipped; probe build 94 passed, 2 skipped; Pi 5 ZTS and NTS 37 passed, 59 skipped; Jetson 35 passed, 61 skipped.
