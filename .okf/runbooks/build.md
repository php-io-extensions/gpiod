---
type: Runbook
title: Build, install, test
description: Install script, gpio-sim, the real line test and probe builds.
resource: install-debian-trixie.sh
tags: [gpiod, build, linux, gpio-sim]
status: draft
generated: { by: claude-opus/5.5, at: 2026-12-14T22:32:26-05:00 }
sources:
  - id: src
    resource: install-debian-trixie.sh
    title: install-debian-trixie.sh
---

# Overview

`bash install-debian-trixie.sh` builds for the `php` on `PATH`, fails on a warning from `src/` or `lib/`, installs and enables the module.[^src]

`composer install`, then `php -d memory_limit=128M vendor/bin/pest --ci`.

- **gpio-sim**: `sudo modprobe gpio-sim` and run the suite with `sudo`. `tests/GpioSim.php` makes chips in configfs and removes them after each test. Raspberry Pi OS and Jetson Linux kernels have no gpio-sim, and those tests skip there.
- **`GPIOD_LINE=/dev/gpiochip0,17`**: a free line with nothing wired to it. Its own pull resistors make the edges, one test drives it, and it is handed back as an input.
- **Probes**: configure with `--enable-gpiod-probes`. env `PHPGD_PROBE_OFF=<site id>` then turns one refusal off. Never ship that build.

[^src]: installer
