<?php

/** @generate-class-entries */

/**
 * @var int
 * @cvalue GPIOD_INFO_EVENT_LINE_REQUESTED
 */
const GPIOD_INFO_EVENT_LINE_REQUESTED = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_INFO_EVENT_LINE_RELEASED
 */
const GPIOD_INFO_EVENT_LINE_RELEASED = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_INFO_EVENT_LINE_CONFIG_CHANGED
 */
const GPIOD_INFO_EVENT_LINE_CONFIG_CHANGED = UNKNOWN;

/**
 * A snapshot of one line's state.
 *
 * @strict-properties
 * @not-serializable
 */
final class gpiod_line_info
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * A change of a watched line's state.
 *
 * @strict-properties
 * @not-serializable
 */
final class gpiod_info_event
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** Free a line info object. */
function gpiod_line_info_free(gpiod_line_info $info): void {}

/** Copy a line info object. */
function gpiod_line_info_copy(gpiod_line_info $info): ?gpiod_line_info {}

/** Get the offset of the line. */
function gpiod_line_info_get_offset(gpiod_line_info $info): int {}

/** Get the name of the line. */
function gpiod_line_info_get_name(gpiod_line_info $info): ?string {}

/** Check if the line is in use. */
function gpiod_line_info_is_used(gpiod_line_info $info): bool {}

/** Get the name of the consumer of the line. */
function gpiod_line_info_get_consumer(gpiod_line_info $info): ?string {}

/** Get the direction setting of the line. */
function gpiod_line_info_get_direction(gpiod_line_info $info): int {}

/** Get the edge detection setting of the line. */
function gpiod_line_info_get_edge_detection(gpiod_line_info $info): int {}

/** Get the bias setting of the line. */
function gpiod_line_info_get_bias(gpiod_line_info $info): int {}

/** Get the drive setting of the line. */
function gpiod_line_info_get_drive(gpiod_line_info $info): int {}

/** Check if the logical value of the line is inverted compared to the physical. */
function gpiod_line_info_is_active_low(gpiod_line_info $info): bool {}

/** Check if the line is debounced (either by hardware or by the kernel software debouncer). */
function gpiod_line_info_is_debounced(gpiod_line_info $info): bool {}

/** Get the debounce period of the line, in microseconds. */
function gpiod_line_info_get_debounce_period_us(gpiod_line_info $info): int {}

/** Get the event clock setting used for edge event timestamps for the line. */
function gpiod_line_info_get_event_clock(gpiod_line_info $info): int {}

/** Free the info event object and release all associated resources. */
function gpiod_info_event_free(gpiod_info_event $event): void {}

/** Get the event type of the status change event. */
function gpiod_info_event_get_event_type(gpiod_info_event $event): int {}

/** Get the timestamp of the event. A float on a 32-bit PHP, as hrtime(true) is: an int there holds 2.1 seconds of nanoseconds. */
function gpiod_info_event_get_timestamp_ns(gpiod_info_event $event): int|float {}

/** Get the snapshot of line-info associated with the event. */
function gpiod_info_event_get_line_info(gpiod_info_event $event): gpiod_line_info {}
