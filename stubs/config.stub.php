<?php

/** @generate-class-entries */

/**
 * Which lines a request takes, and how each is set.
 *
 * @strict-properties
 * @not-serializable
 */
final class gpiod_line_config
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * Options of a request as a whole.
 *
 * @strict-properties
 * @not-serializable
 */
final class gpiod_request_config
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** Create a new line config object. */
function gpiod_line_config_new(): ?gpiod_line_config {}

/** Free the line config object and release all associated resources. */
function gpiod_line_config_free(gpiod_line_config $config): void {}

/** Reset the line config object. */
function gpiod_line_config_reset(gpiod_line_config $config): void {}

/** Add line settings for a set of offsets. */
function gpiod_line_config_add_line_settings(gpiod_line_config $config, ?array $offsets, int $num_offsets, ?gpiod_line_settings $settings): int {}

/** Get line settings for offset. */
function gpiod_line_config_get_line_settings(gpiod_line_config $config, int $offset): ?gpiod_line_settings {}

/** Set output values for a number of lines. */
function gpiod_line_config_set_output_values(gpiod_line_config $config, ?array $values, int $num_values): int {}

/** Get the number of configured line offsets. */
function gpiod_line_config_get_num_configured_offsets(gpiod_line_config $config): int {}

/** Get configured offsets. */
function gpiod_line_config_get_configured_offsets(gpiod_line_config $config, ?array &$offsets, int $max_offsets): int {}

/** Create a new request config object. */
function gpiod_request_config_new(): ?gpiod_request_config {}

/** Free the request config object and release all associated resources. */
function gpiod_request_config_free(gpiod_request_config $config): void {}

/** Set the consumer name for the request. */
function gpiod_request_config_set_consumer(gpiod_request_config $config, ?string $consumer): void {}

/** Get the consumer name configured in the request config. */
function gpiod_request_config_get_consumer(gpiod_request_config $config): ?string {}

/** Set the size of the kernel event buffer for the request. */
function gpiod_request_config_set_event_buffer_size(gpiod_request_config $config, int $event_buffer_size): void {}

/** Get the edge event buffer size for the request config. */
function gpiod_request_config_get_event_buffer_size(gpiod_request_config $config): int {}
