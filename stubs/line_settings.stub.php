<?php

/** @generate-class-entries */

/**
 * @var int
 * @cvalue GPIOD_LINE_VALUE_ERROR
 */
const GPIOD_LINE_VALUE_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_VALUE_INACTIVE
 */
const GPIOD_LINE_VALUE_INACTIVE = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_VALUE_ACTIVE
 */
const GPIOD_LINE_VALUE_ACTIVE = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_DIRECTION_AS_IS
 */
const GPIOD_LINE_DIRECTION_AS_IS = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_DIRECTION_INPUT
 */
const GPIOD_LINE_DIRECTION_INPUT = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_DIRECTION_OUTPUT
 */
const GPIOD_LINE_DIRECTION_OUTPUT = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_EDGE_NONE
 */
const GPIOD_LINE_EDGE_NONE = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_EDGE_RISING
 */
const GPIOD_LINE_EDGE_RISING = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_EDGE_FALLING
 */
const GPIOD_LINE_EDGE_FALLING = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_EDGE_BOTH
 */
const GPIOD_LINE_EDGE_BOTH = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_BIAS_AS_IS
 */
const GPIOD_LINE_BIAS_AS_IS = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_BIAS_UNKNOWN
 */
const GPIOD_LINE_BIAS_UNKNOWN = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_BIAS_DISABLED
 */
const GPIOD_LINE_BIAS_DISABLED = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_BIAS_PULL_UP
 */
const GPIOD_LINE_BIAS_PULL_UP = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_BIAS_PULL_DOWN
 */
const GPIOD_LINE_BIAS_PULL_DOWN = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_DRIVE_PUSH_PULL
 */
const GPIOD_LINE_DRIVE_PUSH_PULL = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_DRIVE_OPEN_DRAIN
 */
const GPIOD_LINE_DRIVE_OPEN_DRAIN = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_DRIVE_OPEN_SOURCE
 */
const GPIOD_LINE_DRIVE_OPEN_SOURCE = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_CLOCK_MONOTONIC
 */
const GPIOD_LINE_CLOCK_MONOTONIC = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_CLOCK_REALTIME
 */
const GPIOD_LINE_CLOCK_REALTIME = UNKNOWN;

/**
 * @var int
 * @cvalue GPIOD_LINE_CLOCK_HTE
 */
const GPIOD_LINE_CLOCK_HTE = UNKNOWN;

/**
 * The settings of a line, to be added to a line config.
 *
 * @strict-properties
 * @not-serializable
 */
final class gpiod_line_settings
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** Create a new line settings object. */
function gpiod_line_settings_new(): ?gpiod_line_settings {}

/** Free the line settings object and release all associated resources. */
function gpiod_line_settings_free(gpiod_line_settings $settings): void {}

/** Reset the line settings object to its default values. */
function gpiod_line_settings_reset(gpiod_line_settings $settings): void {}

/** Copy the line settings object. */
function gpiod_line_settings_copy(gpiod_line_settings $settings): ?gpiod_line_settings {}

/** Set direction. */
function gpiod_line_settings_set_direction(gpiod_line_settings $settings, int $direction): int {}

/** Get direction. */
function gpiod_line_settings_get_direction(gpiod_line_settings $settings): int {}

/** Set edge detection. */
function gpiod_line_settings_set_edge_detection(gpiod_line_settings $settings, int $edge): int {}

/** Get edge detection. */
function gpiod_line_settings_get_edge_detection(gpiod_line_settings $settings): int {}

/** Set bias. */
function gpiod_line_settings_set_bias(gpiod_line_settings $settings, int $bias): int {}

/** Get bias. */
function gpiod_line_settings_get_bias(gpiod_line_settings $settings): int {}

/** Set drive. */
function gpiod_line_settings_set_drive(gpiod_line_settings $settings, int $drive): int {}

/** Get drive. */
function gpiod_line_settings_get_drive(gpiod_line_settings $settings): int {}

/** Set active-low setting. */
function gpiod_line_settings_set_active_low(gpiod_line_settings $settings, bool $active_low): void {}

/** Get active-low setting. */
function gpiod_line_settings_get_active_low(gpiod_line_settings $settings): bool {}

/** Set debounce period. */
function gpiod_line_settings_set_debounce_period_us(gpiod_line_settings $settings, int $period): void {}

/** Get debounce period. */
function gpiod_line_settings_get_debounce_period_us(gpiod_line_settings $settings): int {}

/** Set event clock. */
function gpiod_line_settings_set_event_clock(gpiod_line_settings $settings, int $event_clock): int {}

/** Get event clock setting. */
function gpiod_line_settings_get_event_clock(gpiod_line_settings $settings): int {}

/** Set the output value. */
function gpiod_line_settings_set_output_value(gpiod_line_settings $settings, int $value): int {}

/** Get the output value. */
function gpiod_line_settings_get_output_value(gpiod_line_settings $settings): int {}
