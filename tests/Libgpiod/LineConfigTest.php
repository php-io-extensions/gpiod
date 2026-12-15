<?php

// SPDX-License-Identifier: GPL-2.0-or-later
// Ported from libgpiod 2.2.5, tests/tests-line-config.c: the same cases under the same names.

declare(strict_types=1);

/** @return array{int, list<int>} what gpiod_line_config_get_configured_offsets() answers and fills in */
function configured(gpiod_line_config $config, int $max): array
{
    $count = gpiod_line_config_get_configured_offsets($config, $offsets, $max);

    return [$count, $offsets];
}

test('too_many_lines', function (): void {
    $config = held(gpiod_line_config_new());

    expect(gpiod_line_config_add_line_settings($config, range(0, 64), 65, settings()))->toBe(-1)
        ->and(gpiod_errno())->toBe(Errno::E2BIG->value);
});

test('get_line_settings and reset_config', function (): void {
    $config = lines([0, 1, 2, 3], settings(['direction' => GPIOD_LINE_DIRECTION_INPUT, 'bias' => GPIOD_LINE_BIAS_PULL_DOWN]));
    $retrieved = held(gpiod_line_config_get_line_settings($config, 2));

    expect(gpiod_line_settings_get_direction($retrieved))->toBe(GPIOD_LINE_DIRECTION_INPUT)
        ->and(gpiod_line_settings_get_bias($retrieved))->toBe(GPIOD_LINE_BIAS_PULL_DOWN);

    gpiod_line_config_reset($config);
    expect(gpiod_line_config_get_line_settings($config, 2))->toBeNull()
        ->and(gpiod_errno())->toBe(Errno::ENOENT->value);
});

test('too_many_attrs', function (): void {
    $chip = openChip(sim(8));
    $config = held(gpiod_line_config_new());
    $settings = settings();

    foreach ([
        ['direction' => GPIOD_LINE_DIRECTION_OUTPUT, 'output_value' => GPIOD_LINE_VALUE_ACTIVE],
        ['direction' => GPIOD_LINE_DIRECTION_INPUT, 'debounce_period_us' => 1000, 'edge_detection' => GPIOD_LINE_EDGE_BOTH],
        ['bias' => GPIOD_LINE_BIAS_PULL_UP],
        ['bias' => GPIOD_LINE_BIAS_PULL_DOWN],
        ['bias' => GPIOD_LINE_BIAS_DISABLED],
        ['active_low' => true],
        ['edge_detection' => GPIOD_LINE_EDGE_FALLING],
        ['event_clock' => GPIOD_LINE_CLOCK_REALTIME],
    ] as $offset => $set) {
        change($settings, $set);
        addLines($config, [$offset], $settings);
    }
    gpiod_line_settings_reset($settings);
    change($settings, ['direction' => GPIOD_LINE_DIRECTION_OUTPUT, 'drive' => GPIOD_LINE_DRIVE_OPEN_DRAIN]);
    addLines($config, [8], $settings);
    change($settings, ['drive' => GPIOD_LINE_DRIVE_OPEN_SOURCE]);
    addLines($config, [9], $settings);

    expect(gpiod_chip_request_lines($chip, null, $config))->toBeNull()
        ->and(gpiod_errno())->toBe(Errno::E2BIG->value);
});

test('null_settings', function (): void {
    $settings = held(gpiod_line_config_get_line_settings(lines([0, 1, 2, 3]), 2));

    expect(gpiod_line_settings_get_direction($settings))->toBe(GPIOD_LINE_DIRECTION_AS_IS);
});

test('null_and_0_offsets', function (): void {
    $config = held(gpiod_line_config_new());

    foreach ([[null, 4], [[0, 1, 2, 3], 0]] as [$offsets, $count]) {
        expect(gpiod_line_config_add_line_settings($config, $offsets, $count, settings()))->toBe(-1)
            ->and(gpiod_errno())->toBe(Errno::EINVAL->value);
    }
});

test('get_offsets', function (): void {
    $config = lines([2, 4]);
    addLines($config, [6, 7]);

    expect(configured($config, 4))->toBe([4, [2, 4, 6, 7]]);
});

test('get_0_offsets, get_less_offsets_than_configured, get_more_offsets_than_configured', function (): void {
    $config = lines([0, 1, 2, 3]);

    expect(configured(held(gpiod_line_config_new()), 0))->toBe([0, []])
        ->and(configured($config, 0))->toBe([0, []])
        ->and(configured($config, 3))->toBe([3, [0, 1, 2]])
        ->and(configured($config, 8))->toBe([4, [0, 1, 2, 3]])
        ->and(gpiod_line_config_get_num_configured_offsets($config))->toBe(4);
});

test('set_global_output_values and read_back_global_output_values', function (): void {
    $sim = sim(4);
    $values = [GPIOD_LINE_VALUE_ACTIVE, GPIOD_LINE_VALUE_INACTIVE, GPIOD_LINE_VALUE_ACTIVE, GPIOD_LINE_VALUE_INACTIVE];
    $config = lines([0, 1, 2, 3], settings(['direction' => GPIOD_LINE_DIRECTION_OUTPUT, 'output_value' => GPIOD_LINE_VALUE_ACTIVE]));

    expect(gpiod_line_config_set_output_values($config, $values, 4))->toBe(0)
        ->and(gpiod_line_settings_get_output_value(held(gpiod_line_config_get_line_settings($config, 1))))->toBe(GPIOD_LINE_VALUE_INACTIVE);

    request(openChip($sim), $config);
    expect(array_map($sim->value(...), [0, 1, 2, 3]))->toBe([1, 0, 1, 0]);
});

test('set_output_values_invalid_value, set_output_values_bad_args, set_output_values_too_many_values', function (?array $values, int $count): void {
    expect(gpiod_line_config_set_output_values(held(gpiod_line_config_new()), $values, $count))->toBe(-1)
        ->and(gpiod_errno())->toBe(Errno::EINVAL->value);
})->with([
    'an invalid value' => [[1, 0, 999, 0], 4],
    'null' => [null, 4],
    'none' => [[1, 0, 1, 0], 0],
    '65' => [array_fill(0, 65, 1), 65],
]);

test('handle_duplicate_offsets', function (): void {
    $config = lines([0, 2, 2, 3]);

    expect(gpiod_line_config_get_num_configured_offsets($config))->toBe(3)
        ->and(configured($config, 3))->toBe([3, [0, 2, 3]]);
});

test('update_existing_offset_in_full_config', function (): void {
    $config = lines(range(0, 63));
    addLines($config, [0], settings(['direction' => GPIOD_LINE_DIRECTION_INPUT]));

    expect(gpiod_line_config_get_num_configured_offsets($config))->toBe(64);
});
