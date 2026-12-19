<?php

/** @generate-class-entries */

/**
 * An open GPIO chip.
 *
 * @strict-properties
 * @not-serializable
 */
final class gpiod_chip
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * What a chip says about itself.
 *
 * @strict-properties
 * @not-serializable
 */
final class gpiod_chip_info
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** The errno of the last call in this thread that failed; 0 until one does. */
function gpiod_errno(): int {}

/** Open a chip by path. */
function gpiod_chip_open(?string $path): ?gpiod_chip {}

/** Close the chip and release all associated resources. */
function gpiod_chip_close(gpiod_chip $chip): void {}

/** Get information about the chip. */
function gpiod_chip_get_info(gpiod_chip $chip): ?gpiod_chip_info {}

/** Get the path used to open the chip. */
function gpiod_chip_get_path(gpiod_chip $chip): string {}

/** Get a snapshot of information about a line. */
function gpiod_chip_get_line_info(gpiod_chip $chip, int $offset): ?gpiod_line_info {}

/** Get a snapshot of the status of a line and start watching it for future changes. */
function gpiod_chip_watch_line_info(gpiod_chip $chip, int $offset): ?gpiod_line_info {}

/** Stop watching a line for status changes. */
function gpiod_chip_unwatch_line_info(gpiod_chip $chip, int $offset): int {}

/** Get the file descriptor associated with the chip. */
function gpiod_chip_get_fd(gpiod_chip $chip): int {}

/** Wait for line status change events on any of the watched lines on the chip. The timeout is an int, or a whole float: an int on a 32-bit PHP holds 2.1 seconds of nanoseconds. */
function gpiod_chip_wait_info_event(gpiod_chip $chip, int|float $timeout_ns): int {}

/** Read a single line status change event from the chip. */
function gpiod_chip_read_info_event(gpiod_chip $chip): ?gpiod_info_event {}

/** Map a line's name to its offset within the chip. */
function gpiod_chip_get_line_offset_from_name(gpiod_chip $chip, ?string $name): int {}

/** Request a set of lines for exclusive usage. */
function gpiod_chip_request_lines(gpiod_chip $chip, ?gpiod_request_config $req_cfg, ?gpiod_line_config $line_cfg): ?gpiod_line_request {}

/** Free the chip info object. */
function gpiod_chip_info_free(gpiod_chip_info $info): void {}

/** Get the name of the chip as represented in the kernel. */
function gpiod_chip_info_get_name(gpiod_chip_info $info): string {}

/** Get the label of the chip as represented in the kernel. */
function gpiod_chip_info_get_label(gpiod_chip_info $info): string {}

/** Get the number of lines exposed by the chip. */
function gpiod_chip_info_get_num_lines(gpiod_chip_info $info): int {}

/** Check if the file pointed to by path is a GPIO chip character device. */
function gpiod_is_gpiochip_device(?string $path): bool {}

/** Get the API version of the library as a human-readable string. */
function gpiod_api_version(): string {}
