# Log

## 2026-12-18

* **32-bit PHP, wait timeouts**: `gpiod_chip_wait_info_event` and `gpiod_line_request_wait_edge_events` take `$timeout_ns` as `int|float`. A 32-bit PHP int holds 2.1 seconds of nanoseconds, so a longer wait could not be asked for there; a whole float within 64 bits is taken, any other float is a `ValueError` ([functions](api/functions.md)).
* **PHP 8.6**: the object offset is taken with C's `offsetof`. PHP 8.6 removed the `XtOffsetOf` macro, so `src/` did not compile there.
* **32-bit PHP, unsigned ints**: every `unsigned int` argument and every offset in an array was refused on `armhf` ("between 0 and -1"), because the bound was `(zend_long) UINT_MAX`, which is -1 where `zend_long` is 32 bits. `phpgd_u32()` and `phpgd_offsets_in()` in `src/runtime.c` take the value by its bits there, as ext-drm does; on a 64-bit PHP the checks are unchanged. The short-array test asserts the refusal of -1 on 64-bit and what libgpiod does with it on 32-bit.
* **Version**: 0.12.0 in `composer.json` and `PHP_GPIOD_VERSION` (`php_gpiod.h`); `branch-alias` `dev-main` is `0.12.x-dev`. No API or behaviour change in this step.
* **Tests**: Pest v5, since Pest v4 does not install on PHP 8.6.
* **CI**: builds and tests PHP 8.6 beside 8.4 and 8.5; `.github/workflows/apt.yml` asks `php-io-extensions/apt` to build and publish a pushed `v*` tag.
* **32-bit PHP**: `gpiod_edge_event_get_timestamp_ns` and `gpiod_info_event_get_timestamp_ns` answer a float there and are declared `int|float` ([functions](api/functions.md)). On a 64-bit PHP they answer an int as before.

## 2026-12-14

* Bundle created with ext-gpiod 0.11.0: libgpiod 2.2.5 compiled in, 96 of 96 functions and 26 of 26 constants. [functions](api/functions.md), [handles](architecture/handles.md), [library](architecture/library.md), [build](runbooks/build.md).
* Built without a warning from `src/` or `lib/` on PHP 8.4: x86_64 Ubuntu 24.04 (kernel 7.0) NTS and ZTS, Pi 5 (kernel 6.18) ZTS and NTS, Jetson Orin (Jetson Linux R39) ZTS; on the Pi also with `-std=gnu23`.
* x86_64, on gpio-sim: 90 passed, 5 skipped (the probes and the real line), NTS and ZTS; the probe build 93 passed. Pi 5, GPIO17 as the real line: 36 passed, 59 skipped for want of gpio-sim. Jetson: 34 passed, 61 skipped.
* **Out-arrays** are `?array &$name`, so a variable holding anything but an array or null is a `TypeError`. `config.m4` names the bundled headers through `$ext_srcdir`.
* Rebuilt and rerun after that: x86_64 NTS and ZTS 91 passed, 5 skipped; probe build 94 passed, 2 skipped; Pi 5 ZTS and NTS 37 passed, 59 skipped; Jetson 35 passed, 61 skipped.
