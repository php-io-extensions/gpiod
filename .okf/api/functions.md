---
type: API
title: Functions
description: Results, errno, arrays, strings and integers across the boundary.
resource: stubs/
tags: [gpiod, libgpiod, api]
status: draft
generated: { by: claude-fable/5.2, at: 2026-12-19T02:15:02Z }
sources:
  - id: src
    resource: stubs/
    title: stubs/
---

# Overview

All 96 functions and 26 constants of `gpiod.h`, in the global namespace. `scripts/support.php` writes [SUPPORT.md](../../SUPPORT.md) from the bundled header.[^src]

- **Errno**: a function that answers -1, or null for an object, keeps its errno for `gpiod_errno()`. It starts each PHP request at 0 and is per thread. A null name or consumer is an answer, not a failure, and leaves it alone.
- **`gpiod_is_gpiochip_device()`** answers false without an errno, as libgpiod does.
- **In arrays** (`offsets`, `values`) are nullable where libgpiod checks for NULL and answers `EINVAL`. Elements must be ints.
- **Out arrays** are by reference. The offsets calls always assign; the value calls assign only when they answered 0.
- **Integers**: `unsigned int`, `size_t` and `unsigned long` parameters refuse what does not fit. Timestamps are `uint64_t` nanoseconds in a PHP int; on a 32-bit PHP, where an int holds 2.1 seconds of nanoseconds, the two `*_get_timestamp_ns` functions answer a float, as `hrtime(true)` does there (declared `int|float`). The two wait calls take `$timeout_ns` the same way: an int, or a whole float within 64 bits, read by `phpgd_timeout_ns()`; any other float is a `ValueError`. Enum parameters go through as they are: libgpiod answers `EINVAL` to an unknown one and puts its default in place.
- **Blocking**: `gpiod_line_request_read_edge_events()` and `gpiod_chip_read_info_event()` block until there is an event. The wait calls take nanoseconds, and a negative timeout waits without end.

[^src]: stubs
