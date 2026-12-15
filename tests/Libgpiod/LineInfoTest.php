<?php

// SPDX-License-Identifier: GPL-2.0-or-later
// Ported from libgpiod 2.2.5, tests/tests-line-info.c: the same cases under the same names.

declare(strict_types=1);

/**
 * Requests one line per entry, each with its settings, and answers the line infos.
 *
 * @param  list<array<string, int|bool>>  $sets
 * @return list<gpiod_line_info>
 */
function requestedInfos(array $sets): array
{
    $chip = openChip(sim(8));
    $config = held(gpiod_line_config_new());
    foreach ($sets as $offset => $set) {
        addLines($config, [$offset], settings($set));
    }
    $request = gpiod_chip_request_lines($chip, null, $config);
    if (is_null($request) && gpiod_errno() === Errno::EOPNOTSUPP->value) {
        test()->markTestSkipped('HTE support not available');
    }
    held($request);

    return array_map(fn (int $offset): gpiod_line_info => held(gpiod_chip_get_line_info($chip, $offset)), array_keys($sets));
}

test('get_line_info_good and copy_line_info', function (): void {
    $info = held(gpiod_chip_get_line_info(openChip(sim(8)), 3));
    $copy = held(gpiod_line_info_copy($info));

    expect(gpiod_line_info_get_offset($info))->toBe(3)
        ->and($copy)->not->toBe($info)
        ->and(gpiod_line_info_get_offset($copy))->toBe(3)
        ->and(gpiod_line_info_get_name($info))->toBeNull()
        ->and(gpiod_line_info_get_consumer($info))->toBeNull();
});

test('get_line_info_offset_out_of_range', function (): void {
    expect(gpiod_chip_get_line_info(openChip(sim(8)), 8))->toBeNull()
        ->and(gpiod_errno())->toBe(Errno::EINVAL->value);
});

test('line_info_basic_properties', function (): void {
    $sim = sim(8, names: [1 => 'foo', 2 => 'bar', 4 => 'baz', 5 => 'xyz'],
        hogs: [3 => ['hog3', 'output-high'], 4 => ['hog4', 'output-low']]);
    $info = held(gpiod_chip_get_line_info(openChip($sim), 4));

    expect(gpiod_line_info_get_offset($info))->toBe(4)
        ->and(gpiod_line_info_get_name($info))->toBe('baz')
        ->and(gpiod_line_info_get_consumer($info))->toBe('hog4')
        ->and(gpiod_line_info_is_used($info))->toBeTrue()
        ->and(gpiod_line_info_get_direction($info))->toBe(GPIOD_LINE_DIRECTION_OUTPUT)
        ->and(gpiod_line_info_get_edge_detection($info))->toBe(GPIOD_LINE_EDGE_NONE)
        ->and(gpiod_line_info_is_active_low($info))->toBeFalse()
        ->and(gpiod_line_info_get_bias($info))->toBe(GPIOD_LINE_BIAS_UNKNOWN)
        ->and(gpiod_line_info_get_drive($info))->toBe(GPIOD_LINE_DRIVE_PUSH_PULL)
        ->and(gpiod_line_info_get_event_clock($info))->toBe(GPIOD_LINE_CLOCK_MONOTONIC)
        ->and(gpiod_line_info_is_debounced($info))->toBeFalse()
        ->and(gpiod_line_info_get_debounce_period_us($info))->toBe(0);
});

test('direction_settings', function (): void {
    $infos = requestedInfos([
        ['direction' => GPIOD_LINE_DIRECTION_OUTPUT],
        ['direction' => GPIOD_LINE_DIRECTION_INPUT],
        ['direction' => GPIOD_LINE_DIRECTION_AS_IS],
    ]);

    expect(array_map(gpiod_line_info_get_direction(...), $infos))
        ->toBe([GPIOD_LINE_DIRECTION_OUTPUT, GPIOD_LINE_DIRECTION_INPUT, GPIOD_LINE_DIRECTION_INPUT]);
});

test('active_high', function (): void {
    expect(gpiod_line_info_is_active_low(requestedInfos([['active_low' => true]])[0]))->toBeTrue();
});

test('edge_detection_settings', function (): void {
    $edges = [GPIOD_LINE_EDGE_NONE, GPIOD_LINE_EDGE_RISING, GPIOD_LINE_EDGE_FALLING, GPIOD_LINE_EDGE_BOTH];
    $infos = requestedInfos(array_map(fn (int $edge): array => ['edge_detection' => $edge], $edges));

    expect(array_map(gpiod_line_info_get_edge_detection(...), $infos))->toBe($edges);
});

test('bias_settings', function (): void {
    $output = ['direction' => GPIOD_LINE_DIRECTION_OUTPUT];
    $biases = [GPIOD_LINE_BIAS_DISABLED, GPIOD_LINE_BIAS_PULL_DOWN, GPIOD_LINE_BIAS_PULL_UP];
    $infos = requestedInfos([$output, ...array_map(fn (int $bias): array => [...$output, 'bias' => $bias], $biases)]);

    expect(array_map(gpiod_line_info_get_bias(...), $infos))->toBe([GPIOD_LINE_BIAS_UNKNOWN, ...$biases]);
});

test('drive_settings', function (): void {
    $drives = [GPIOD_LINE_DRIVE_PUSH_PULL, GPIOD_LINE_DRIVE_OPEN_DRAIN, GPIOD_LINE_DRIVE_OPEN_SOURCE];
    $infos = requestedInfos(array_map(fn (int $drive): array => ['direction' => GPIOD_LINE_DIRECTION_OUTPUT, 'drive' => $drive], $drives));

    expect(array_map(gpiod_line_info_get_drive(...), $infos))->toBe($drives);
});

test('debounce_period', function (): void {
    $info = requestedInfos([['edge_detection' => GPIOD_LINE_EDGE_BOTH, 'debounce_period_us' => 1000]])[0];

    expect(gpiod_line_info_is_debounced($info))->toBeTrue()
        ->and(gpiod_line_info_get_debounce_period_us($info))->toBe(1000);
});

test('event_clock', function (array $clocks): void {
    $infos = requestedInfos(array_map(fn (int $clock): array => ['event_clock' => $clock], $clocks));

    expect(array_map(gpiod_line_info_get_event_clock(...), $infos))->toBe($clocks);
})->with([
    'monotonic and realtime' => [[GPIOD_LINE_CLOCK_MONOTONIC, GPIOD_LINE_CLOCK_REALTIME]],
    'hardware timestamps' => [[GPIOD_LINE_CLOCK_MONOTONIC, GPIOD_LINE_CLOCK_REALTIME, GPIOD_LINE_CLOCK_HTE]],
]);
