<?php

/** @generate-class-entries */

/**
 * Lines this process holds.
 *
 * @strict-properties
 * @not-serializable
 */
final class gpiod_line_request
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** Release the requested lines and free all associated resources. */
function gpiod_line_request_release(gpiod_line_request $request): void {}

/** Get the name of the chip this request was made on. */
function gpiod_line_request_get_chip_name(gpiod_line_request $request): string {}

/** Get the number of lines in the request. */
function gpiod_line_request_get_num_requested_lines(gpiod_line_request $request): int {}

/** Get the offsets of the lines in the request. */
function gpiod_line_request_get_requested_offsets(gpiod_line_request $request, ?array &$offsets, int $max_offsets): int {}

/** Get the value of a single requested line. */
function gpiod_line_request_get_value(gpiod_line_request $request, int $offset): int {}

/** Get the values of a subset of requested lines. */
function gpiod_line_request_get_values_subset(gpiod_line_request $request, int $num_values, ?array $offsets, ?array &$values): int {}

/** Get the values of all requested lines. */
function gpiod_line_request_get_values(gpiod_line_request $request, ?array &$values): int {}

/** Set the value of a single requested line. */
function gpiod_line_request_set_value(gpiod_line_request $request, int $offset, int $value): int {}

/** Set the values of a subset of requested lines. */
function gpiod_line_request_set_values_subset(gpiod_line_request $request, int $num_values, ?array $offsets, ?array $values): int {}

/** Set the values of all lines associated with a request. */
function gpiod_line_request_set_values(gpiod_line_request $request, ?array $values): int {}

/** Update the configuration of lines associated with a line request. */
function gpiod_line_request_reconfigure_lines(gpiod_line_request $request, ?gpiod_line_config $config): int {}

/** Get the file descriptor associated with a line request. */
function gpiod_line_request_get_fd(gpiod_line_request $request): int {}

/** Wait for edge events on any of the requested lines. The timeout is an int, or a whole float: an int on a 32-bit PHP holds 2.1 seconds of nanoseconds. */
function gpiod_line_request_wait_edge_events(gpiod_line_request $request, int|float $timeout_ns): int {}

/** Read a number of edge events from a line request. */
function gpiod_line_request_read_edge_events(gpiod_line_request $request, ?gpiod_edge_event_buffer $buffer, int $max_events): int {}
