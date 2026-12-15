<?php

// SPDX-License-Identifier: GPL-2.0-or-later
// Ported from libgpiod 2.2.5, tests/tests-line-request.c: the same cases under the same names.

declare(strict_types=1);

test('request_fails_with_no_offsets, request_fails_with_no_line_config, request_fails_with_offset_out_of_bounds', function (): void {
    $chip = openChip(sim(4));

    foreach ([held(gpiod_line_config_new()), null, lines([2, 6])] as $config) {
        expect(gpiod_chip_request_lines($chip, null, $config))->toBeNull()
            ->and(gpiod_errno())->toBe(Errno::EINVAL->value);
    }
});

test('set_consumer and empty_consumer', function (): void {
    $chip = openChip(sim(4));
    $options = held(gpiod_request_config_new());
    gpiod_request_config_set_consumer($options, 'foobar');
    request($chip, lines([2]), $options);
    request($chip, lines([3]));
    $named = held(gpiod_chip_get_line_info($chip, 2));

    expect(gpiod_line_info_is_used($named))->toBeTrue()
        ->and(gpiod_line_info_get_consumer($named))->toBe('foobar')
        ->and(gpiod_line_info_get_consumer(held(gpiod_chip_get_line_info($chip, 3))))->toBe('?');
});

test('default_output_value', function (): void {
    $sim = sim(8);
    $sim->pullDown(2);
    request(openChip($sim), lines([0, 1, 3, 4], settings(['direction' => GPIOD_LINE_DIRECTION_OUTPUT, 'output_value' => GPIOD_LINE_VALUE_ACTIVE])));

    expect(array_map($sim->value(...), [0, 1, 2, 3, 4]))->toBe([1, 1, 0, 1, 1]);
});

test('read_all_values and request_multiple_values_but_read_one', function (): void {
    $sim = sim(8);
    $pulls = [0 => 0, 2 => 1, 4 => 0, 5 => 1, 7 => 1];
    $request = request(openChip($sim), lines(array_keys($pulls), settings(['direction' => GPIOD_LINE_DIRECTION_INPUT])));
    foreach ($pulls as $offset => $up) {
        $up === 1 ? $sim->pullUp($offset) : $sim->pullDown($offset);
    }

    expect(gpiod_line_request_get_values($request, $values))->toBe(0)
        ->and($values)->toBe(array_values($pulls))
        ->and(gpiod_line_request_get_value($request, 5))->toBe(1)
        ->and(gpiod_line_request_get_values_subset($request, 2, [7, 4], $some))->toBe(0)
        ->and($some)->toBe([1, 0]);
});

test('set_all_values', function (): void {
    $sim = sim(8);
    $offsets = [0, 2, 4, 5, 6];
    $request = request(openChip($sim), lines($offsets, settings(['direction' => GPIOD_LINE_DIRECTION_OUTPUT])));

    expect(gpiod_line_request_set_values($request, [1, 0, 1, 1, 1]))->toBe(0)
        ->and(array_map($sim->value(...), $offsets))->toBe([1, 0, 1, 1, 1]);
});

test('set_values_subset_of_lines', function (): void {
    $sim = sim(4);
    $request = request(openChip($sim), lines([0, 1, 2, 3], settings(['direction' => GPIOD_LINE_DIRECTION_OUTPUT])));

    expect(gpiod_line_request_set_values_subset($request, 3, [0, 1, 3], [1, 0, 1]))->toBe(0)
        ->and(array_map($sim->value(...), [0, 1, 3]))->toBe([1, 0, 1]);
});

test('set_line_after_requesting', function (): void {
    $sim = sim(8);
    $request = request(openChip($sim), lines([0, 1, 3, 4], settings(['direction' => GPIOD_LINE_DIRECTION_OUTPUT])));

    expect(gpiod_line_request_set_value($request, 1, GPIOD_LINE_VALUE_ACTIVE))->toBe(0)
        ->and(array_map($sim->value(...), [0, 1, 3, 4]))->toBe([0, 1, 0, 0]);
});

test('request_survives_parent_chip', function (): void {
    $chip = openChip(sim(4));
    $request = request($chip, lines([0], settings(['direction' => GPIOD_LINE_DIRECTION_OUTPUT, 'output_value' => GPIOD_LINE_VALUE_ACTIVE])));
    expect(gpiod_line_request_get_value($request, 0))->toBe(GPIOD_LINE_VALUE_ACTIVE);

    gpiod_chip_close($chip);
    expect(gpiod_line_request_set_value($request, 0, GPIOD_LINE_VALUE_INACTIVE))->toBe(0)
        ->and(gpiod_line_request_get_value($request, 0))->toBe(GPIOD_LINE_VALUE_INACTIVE);
});

test('num_lines_and_offsets, get_requested_offsets_less_and_more, get_chip_name', function (): void {
    $sim = sim(16);
    $offsets = [0, 1, 2, 3, 7, 8, 11, 14];
    $request = request(openChip($sim), lines($offsets));

    expect(gpiod_line_request_get_chip_name($request))->toBe($sim->name)
        ->and(gpiod_line_request_get_num_requested_lines($request))->toBe(8)
        ->and(gpiod_line_request_get_requested_offsets($request, $all, 12))->toBe(8)
        ->and($all)->toBe($offsets)
        ->and(gpiod_line_request_get_requested_offsets($request, $three, 3))->toBe(3)
        ->and($three)->toBe([0, 1, 2]);
});

test('active_low_read_value', function (): void {
    $sim = sim(8);
    $config = lines([2], settings(['active_low' => true, 'direction' => GPIOD_LINE_DIRECTION_INPUT]));
    addLines($config, [3], settings(['active_low' => true, 'direction' => GPIOD_LINE_DIRECTION_OUTPUT, 'output_value' => GPIOD_LINE_VALUE_ACTIVE]));
    $request = request(openChip($sim), $config);
    $sim->pullDown(2);

    expect(gpiod_line_request_get_value($request, 2))->toBe(GPIOD_LINE_VALUE_ACTIVE)
        ->and($sim->value(3))->toBe(0);
});

test('reconfigure_lines', function (): void {
    $sim = sim(4);
    $high = settings(['direction' => GPIOD_LINE_DIRECTION_OUTPUT, 'output_value' => GPIOD_LINE_VALUE_ACTIVE]);
    $low = settings(['direction' => GPIOD_LINE_DIRECTION_OUTPUT]);
    $config = lines([0, 2], $high);
    addLines($config, [1, 3], $low);
    $request = request(openChip($sim), $config);
    expect(array_map($sim->value(...), [0, 1, 2, 3]))->toBe([1, 0, 1, 0]);

    gpiod_line_config_reset($config);
    addLines($config, [0, 2], $low);
    addLines($config, [1, 3], $high);
    expect(gpiod_line_request_reconfigure_lines($request, $config))->toBe(0)
        ->and(array_map($sim->value(...), [0, 1, 2, 3]))->toBe([0, 1, 0, 1]);
});

test('reconfigure_lines_null_config and reconfigure_lines_different_offsets', function (): void {
    $request = request(openChip(sim(8)), lines([0, 1, 2, 3]));

    foreach ([null, lines([2, 4, 5])] as $config) {
        expect(gpiod_line_request_reconfigure_lines($request, $config))->toBe(-1)
            ->and(gpiod_errno())->toBe(Errno::EINVAL->value);
    }
});

test('request_lines_with_unordered_offsets', function (): void {
    $sim = sim(8);
    $request = request(openChip($sim), lines([5, 1, 7, 2, 0, 6], settings(['direction' => GPIOD_LINE_DIRECTION_OUTPUT, 'output_value' => GPIOD_LINE_VALUE_ACTIVE])));

    expect(gpiod_line_request_set_values_subset($request, 4, [7, 1, 6, 0], [0, 1, 0, 0]))->toBe(0)
        ->and(array_map($sim->value(...), [0, 1, 2, 5, 6, 7]))->toBe([0, 1, 1, 1, 0, 0]);
});

test('request_with_bias_set_to_pull_up', function (): void {
    $sim = sim(8);
    request(openChip($sim), lines([3], settings(['direction' => GPIOD_LINE_DIRECTION_INPUT, 'bias' => GPIOD_LINE_BIAS_PULL_UP])));

    expect($sim->value(3))->toBe(1);
});
