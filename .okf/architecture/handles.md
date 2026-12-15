---
type: Module
title: Handles
description: One PHP object per native pointer and class, objects that lie in another's memory, and the refusals.
resource: src/runtime.c
tags: [gpiod, zend, lifetime]
status: draft
generated: { by: claude-opus/5.5, at: 2026-12-14T22:32:26-05:00 }
sources:
  - id: src
    resource: src/runtime.c
    title: src/runtime.c
---

# Overview

A handle is `phpgd_handle { void *ptr; const void *owner; zend_object std; }`. The module global `boxes` maps (address, class) to the live PHP object, per thread, so one native object is one PHP object. Dropping it only removes the entry. `fromPointer(0)` holds NULL and is not entered.[^src]

# Borrowed objects

`gpiod_edge_event_buffer_get_event()` answers an address inside the buffer's event array. `gpiod_info_event_get_line_info()` answers the info its event owns. Both are boxed with `owner` set to the parent's address. When the parent is freed, `phpgd_released()` clears every handle with that owner. A read into the buffer overwrites its events in place, so an event handle from before then shows the new event.

# Refusals

| Site | Without it |
| --- | --- |
| `gpiod-null-handle` | libgpiod asserts on a NULL object: SIGABRT |
| `gpiod-edge-event-borrowed-free` | `free()` on an address inside the buffer, or again by the buffer: SIGABRT |
| `gpiod-line-info-borrowed-free` | the info event frees the info a second time: SIGABRT |

A nullable handle parameter (`req_cfg`, `line_cfg`, `settings`, `config`, `buffer`) takes a NULL handle too, since libgpiod checks those itself. The free calls take NULL.

# Arrays

`gpiod_line_request_set_values()` reads one value per requested line, and the other array calls read as many elements as their count says. `phpgd_offsets_in()` and `phpgd_values_in()` check the PHP array holds that many before copying.

[^src]: runtime
