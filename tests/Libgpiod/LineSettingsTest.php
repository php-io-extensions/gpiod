<?php

// SPDX-License-Identifier: GPL-2.0-or-later
// Ported from libgpiod 2.2.5, tests/tests-line-settings.c: the same cases under the same names.

declare(strict_types=1);

/** Every setting as it is in a new or a reset object. */
function expectDefaults(gpiod_line_settings $settings): void
{
    expect(gpiod_line_settings_get_direction($settings))->toBe(GPIOD_LINE_DIRECTION_AS_IS)
        ->and(gpiod_line_settings_get_edge_detection($settings))->toBe(GPIOD_LINE_EDGE_NONE)
        ->and(gpiod_line_settings_get_bias($settings))->toBe(GPIOD_LINE_BIAS_AS_IS)
        ->and(gpiod_line_settings_get_drive($settings))->toBe(GPIOD_LINE_DRIVE_PUSH_PULL)
        ->and(gpiod_line_settings_get_active_low($settings))->toBeFalse()
        ->and(gpiod_line_settings_get_debounce_period_us($settings))->toBe(0)
        ->and(gpiod_line_settings_get_event_clock($settings))->toBe(GPIOD_LINE_CLOCK_MONOTONIC)
        ->and(gpiod_line_settings_get_output_value($settings))->toBe(GPIOD_LINE_VALUE_INACTIVE);
}

test('default_config', function (): void {
    expectDefaults(settings());
});

test('set_direction, set_edge_detection, set_bias, set_drive, set_event_clock, set_output_value', function (string $name, array $valid, array $invalid, int $fallback): void {
    $settings = settings();
    $set = 'gpiod_line_settings_set_'.$name;
    $get = 'gpiod_line_settings_get_'.$name;

    foreach ($valid as $value) {
        expect($set($settings, $value))->toBe(0)->and($get($settings))->toBe($value);
    }
    foreach ($invalid as $value) {
        $set($settings, $valid[0]);
        expect($set($settings, $value))->toBe(-1)
            ->and(gpiod_errno())->toBe(Errno::EINVAL->value)
            ->and($get($settings))->toBe($fallback);
    }
})->with([
    'direction' => ['direction', [GPIOD_LINE_DIRECTION_INPUT, GPIOD_LINE_DIRECTION_AS_IS, GPIOD_LINE_DIRECTION_OUTPUT], [999], GPIOD_LINE_DIRECTION_AS_IS],
    'edge_detection' => ['edge_detection', [GPIOD_LINE_EDGE_BOTH, GPIOD_LINE_EDGE_NONE, GPIOD_LINE_EDGE_FALLING, GPIOD_LINE_EDGE_RISING], [999], GPIOD_LINE_EDGE_NONE],
    'bias' => ['bias', [GPIOD_LINE_BIAS_DISABLED, GPIOD_LINE_BIAS_AS_IS, GPIOD_LINE_BIAS_PULL_DOWN, GPIOD_LINE_BIAS_PULL_UP], [GPIOD_LINE_BIAS_UNKNOWN, 999], GPIOD_LINE_BIAS_AS_IS],
    'drive' => ['drive', [GPIOD_LINE_DRIVE_OPEN_DRAIN, GPIOD_LINE_DRIVE_PUSH_PULL, GPIOD_LINE_DRIVE_OPEN_SOURCE], [999], GPIOD_LINE_DRIVE_PUSH_PULL],
    'event_clock' => ['event_clock', [GPIOD_LINE_CLOCK_REALTIME, GPIOD_LINE_CLOCK_MONOTONIC, GPIOD_LINE_CLOCK_HTE], [999], GPIOD_LINE_CLOCK_MONOTONIC],
    'output_value' => ['output_value', [GPIOD_LINE_VALUE_ACTIVE, GPIOD_LINE_VALUE_INACTIVE], [999], GPIOD_LINE_VALUE_INACTIVE],
]);

test('set_active_low', function (): void {
    $settings = settings(['active_low' => true]);
    expect(gpiod_line_settings_get_active_low($settings))->toBeTrue();
    gpiod_line_settings_set_active_low($settings, false);
    expect(gpiod_line_settings_get_active_low($settings))->toBeFalse();
});

test('set_debounce_period', function (): void {
    expect(gpiod_line_settings_get_debounce_period_us(settings(['debounce_period_us' => 4000])))->toBe(4000);
});

test('copy_line_settings and reset_settings', function (): void {
    $settings = settings([
        'direction' => GPIOD_LINE_DIRECTION_INPUT,
        'edge_detection' => GPIOD_LINE_EDGE_BOTH,
        'debounce_period_us' => 2000,
        'event_clock' => GPIOD_LINE_CLOCK_REALTIME,
    ]);
    $copy = held(gpiod_line_settings_copy($settings));
    gpiod_line_settings_reset($settings);

    expectDefaults($settings);
    expect($copy)->not->toBe($settings)
        ->and(gpiod_line_settings_get_direction($copy))->toBe(GPIOD_LINE_DIRECTION_INPUT)
        ->and(gpiod_line_settings_get_edge_detection($copy))->toBe(GPIOD_LINE_EDGE_BOTH)
        ->and(gpiod_line_settings_get_debounce_period_us($copy))->toBe(2000)
        ->and(gpiod_line_settings_get_event_clock($copy))->toBe(GPIOD_LINE_CLOCK_REALTIME);
});
