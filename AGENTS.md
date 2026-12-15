# Agent guidance — php-io-extensions/gpiod

1. **Read [`.okf/index.md`](.okf/index.md) first** before changing the API, the C, or packaging. Open only the concepts the change touches.
2. **libgpiod, 1:1, at 2.2.5, compiled in.** One PHP function is one libgpiod function, under its C name, every C parameter its own PHP parameter in C order. Constants are the C constants, registered with `@cvalue`. No defaults, no composites, no conveniences. `lib/libgpiod/` is upstream's and is not edited, except `config.h` and `README.md`, which are ours.
3. **Failure is libgpiod's own**: -1 or null, with the errno kept for `gpiod_errno()`. That function is glue: libgpiod reports through C's `errno`, which PHP code cannot read before something else changes it.
4. **Refusals** are only for a call that would end the process or touch memory it must not. There are three sites: `gpiod-null-handle`, `gpiod-edge-event-borrowed-free` and `gpiod-line-info-borrowed-free`. Everything else passes through, `EINVAL` included. A refusal carries `/* binding:<id> */` on its throw line and a probe test in `tests/Probes` that shows the crash with the check off.
5. **Arrays are copied** into C arrays of the length libgpiod will read, and a shorter PHP array is a `ValueError`. See [`.okf/architecture/handles.md`](.okf/architecture/handles.md).
6. **Ownership.** Dropping a PHP object frees nothing. Each native object has its own free call. An edge event from `gpiod_edge_event_buffer_get_event()` and a line info from `gpiod_info_event_get_line_info()` lie in their parent's memory and are cleared with it.
7. **`bindings.json`**: `glue`, `helpers`, `sites` and `typemap` are Angel's to edit.
8. **The stub is the declaration.** Edit `stubs/*.stub.php`, regenerate with `php84 /opt/homebrew/opt/php@8.4/lib/php/build/gen_stub.php stubs`, commit both. Never hand-edit `*_arginfo.h`. One `src/<group>.c` per stub.
9. **Build** on Linux: `bash install-debian-trixie.sh`. A Mac cannot compile this extension. No warnings from `src/` or `lib/`, on NTS and ZTS. The module exports `get_module` only.
10. **Tests are Pest v4.** `tests/Libgpiod` ports upstream's own cases onto gpio-sim, under upstream's names and licence (GPL-2.0-or-later; `tests/` is not in the distributed package). `GPIOD_LINE` names a real line for `RealLineTest`.
11. **Durable facts go in `.okf`.** Update the concept, bump its `generated.at`, append `.okf/log.md`.
12. **Version** is `PHP_GPIOD_VERSION` in `php_gpiod.h`: 0.11.0. It moves with `composer.json`, and only past a published tag.
