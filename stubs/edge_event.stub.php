<?php

/** @generate-class-entries */

/**
 * @var int
 * @cvalue GPIOD_EDGE_EVENT_RISING_EDGE
 */
const GPIOD_EDGE_EVENT_RISING_EDGE = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_EDGE_EVENT_FALLING_EDGE
 */
const GPIOD_EDGE_EVENT_FALLING_EDGE = UNKNOWN;

/**
 * One edge the kernel saw on a line.
 *
 * @strict-properties
 * @not-serializable
 */
final class gpiod_edge_event
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * Where read edge events are kept.
 *
 * @strict-properties
 * @not-serializable
 */
final class gpiod_edge_event_buffer
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** Free the edge event object. */
function gpiod_edge_event_free(gpiod_edge_event $event): void {}

/** Copy the edge event object. */
function gpiod_edge_event_copy(gpiod_edge_event $event): ?gpiod_edge_event {}

/** Get the event type. */
function gpiod_edge_event_get_event_type(gpiod_edge_event $event): int {}

/** Get the timestamp of the event. A float on a 32-bit PHP, as hrtime(true) is: an int there holds 2.1 seconds of nanoseconds. */
function gpiod_edge_event_get_timestamp_ns(gpiod_edge_event $event): int|float {}

/** Get the offset of the line which triggered the event. */
function gpiod_edge_event_get_line_offset(gpiod_edge_event $event): int {}

/** Get the global sequence number of the event. */
function gpiod_edge_event_get_global_seqno(gpiod_edge_event $event): int {}

/** Get the event sequence number specific to the line. */
function gpiod_edge_event_get_line_seqno(gpiod_edge_event $event): int {}

/** Create a new edge event buffer. */
function gpiod_edge_event_buffer_new(int $capacity): ?gpiod_edge_event_buffer {}

/** Get the capacity (the max number of events that can be stored) of the event buffer. */
function gpiod_edge_event_buffer_get_capacity(gpiod_edge_event_buffer $buffer): int {}

/** Free the edge event buffer and release all associated resources. */
function gpiod_edge_event_buffer_free(gpiod_edge_event_buffer $buffer): void {}

/** Get an event stored in the buffer. */
function gpiod_edge_event_buffer_get_event(gpiod_edge_event_buffer $buffer, int $index): ?gpiod_edge_event {}

/** Get the number of events a buffer has stored. */
function gpiod_edge_event_buffer_get_num_events(gpiod_edge_event_buffer $buffer): int {}
