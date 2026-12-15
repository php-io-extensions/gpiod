<?php

// SPDX-License-Identifier: GPL-2.0-or-later
// Ported from libgpiod 2.2.5, tests/tests-edge-event.c and tests/tests-kernel-uapi.c: the same cases under the same names.

declare(strict_types=1);

/** A simulated chip and a request for its line 2 that detects $edge. */
function edgeRequest(int $edge, array $offsets = [2]): array
{
    $sim = sim(8);
    $request = request(openChip($sim), lines($offsets, settings(['direction' => GPIOD_LINE_DIRECTION_INPUT, 'edge_detection' => $edge])));

    return [$sim, $request, held(gpiod_edge_event_buffer_new(64))];
}

test('edge_event_buffer_capacity and edge_event_buffer_max_capacity', function (): void {
    expect(gpiod_edge_event_buffer_get_capacity(held(gpiod_edge_event_buffer_new(32))))->toBe(32)
        ->and(gpiod_edge_event_buffer_get_capacity(held(gpiod_edge_event_buffer_new(16 * 64 * 2))))->toBe(16 * 64);
});

test('edge_event_wait_timeout', function (): void {
    [, $request] = edgeRequest(GPIOD_LINE_EDGE_BOTH);

    expect(gpiod_line_request_wait_edge_events($request, 1_000_000))->toBe(0);
});

test('cannot_request_lines_in_output_mode_with_edge_detection', function (): void {
    $config = lines([4], settings(['edge_detection' => GPIOD_LINE_EDGE_BOTH, 'direction' => GPIOD_LINE_DIRECTION_OUTPUT]));

    expect(gpiod_chip_request_lines(openChip(sim(8)), null, $config))->toBeNull()
        ->and(gpiod_errno())->toBe(Errno::EINVAL->value);
});

test('read_both_events, with the edges made while this process waits', function (): void {
    [$sim, $request, $buffer] = edgeRequest(GPIOD_LINE_EDGE_BOTH);
    $pulse = $sim->pulseLater(2, 0.05);

    $event = nextEvent($request, $buffer);
    expect(gpiod_edge_event_get_event_type($event))->toBe(GPIOD_EDGE_EVENT_RISING_EDGE)
        ->and(gpiod_edge_event_get_line_offset($event))->toBe(2);
    $rising = gpiod_edge_event_get_timestamp_ns($event);

    $event = nextEvent($request, $buffer);
    expect(gpiod_edge_event_get_event_type($event))->toBe(GPIOD_EDGE_EVENT_FALLING_EDGE)
        ->and(gpiod_edge_event_get_line_offset($event))->toBe(2)
        ->and(gpiod_edge_event_get_timestamp_ns($event))->toBeGreaterThan($rising);
    proc_close($pulse);
});

test('read_rising_edge_event and read_falling_edge_event', function (int $edge, int $type): void {
    [$sim, $request, $buffer] = edgeRequest($edge);
    $sim->pullUp(2);
    $sim->pullDown(2);

    $event = nextEvent($request, $buffer);
    expect(gpiod_edge_event_get_event_type($event))->toBe($type)
        ->and(gpiod_edge_event_get_line_offset($event))->toBe(2)
        ->and(gpiod_line_request_wait_edge_events($request, 1_000_000))->toBe(0);
})->with([
    'rising' => [GPIOD_LINE_EDGE_RISING, GPIOD_EDGE_EVENT_RISING_EDGE],
    'falling' => [GPIOD_LINE_EDGE_FALLING, GPIOD_EDGE_EVENT_FALLING_EDGE],
]);

test('read_rising_edge_event_polled', function (): void {
    [$sim, $request, $buffer] = edgeRequest(GPIOD_LINE_EDGE_RISING);
    $pulse = $sim->pulseLater(2, 0.05);
    $stream = fopen('php://fd/'.gpiod_line_request_get_fd($request), 'r');
    $read = [$stream];
    $write = $except = null;

    expect(stream_select($read, $write, $except, 1))->toBe(1);
    expect(gpiod_edge_event_get_event_type(nextEvent($request, $buffer)))->toBe(GPIOD_EDGE_EVENT_RISING_EDGE);
    proc_close($pulse);
});

test('read_both_events_blocking', function (): void {
    [$sim, $request, $buffer] = edgeRequest(GPIOD_LINE_EDGE_BOTH);
    $pulse = $sim->pulseLater(2, 0.05);

    foreach ([GPIOD_EDGE_EVENT_RISING_EDGE, GPIOD_EDGE_EVENT_FALLING_EDGE] as $type) {
        expect(gpiod_line_request_read_edge_events($request, $buffer, 1))->toBe(1)
            ->and(gpiod_edge_event_get_event_type(gpiod_edge_event_buffer_get_event($buffer, 0)))->toBe($type);
    }
    proc_close($pulse);
});

test('seqno', function (): void {
    [$sim, $request, $buffer] = edgeRequest(GPIOD_LINE_EDGE_BOTH, [2, 3]);
    $sim->pullUp(2);
    $sim->pullUp(3);

    foreach ([[2, 1, 1], [3, 2, 1]] as [$offset, $global, $line]) {
        $event = nextEvent($request, $buffer);
        expect(gpiod_edge_event_get_line_offset($event))->toBe($offset)
            ->and(gpiod_edge_event_get_global_seqno($event))->toBe($global)
            ->and(gpiod_edge_event_get_line_seqno($event))->toBe($line);
    }
});

test('reading_more_events_than_the_queue_contains_doesnt_block', function (): void {
    [$sim, $request, $buffer] = edgeRequest(GPIOD_LINE_EDGE_BOTH);
    for ($i = 0; $i < 7; $i++) {
        $i % 2 === 0 ? $sim->pullUp(2) : $sim->pullDown(2);
        usleep(500);
    }

    expect(gpiod_line_request_read_edge_events($request, $buffer, 12))->toBe(7)
        ->and(gpiod_line_request_wait_edge_events($request, 1000))->toBe(0);
});

test('reading_zero_events_is_a_noop', function (): void {
    [$sim, $request, $buffer] = edgeRequest(GPIOD_LINE_EDGE_BOTH);
    $sim->pullUp(2);

    expect(gpiod_line_request_read_edge_events($request, $buffer, 0))->toBe(0)
        ->and(gpiod_edge_event_buffer_get_num_events($buffer))->toBe(0);
});

test('null_buffer', function (): void {
    [, $request] = edgeRequest(GPIOD_LINE_EDGE_BOTH);

    expect(gpiod_line_request_read_edge_events($request, null, 1))->toBe(-1)
        ->and(gpiod_errno())->toBe(Errno::EINVAL->value);
});

test('get_edge_event_index_out_of_bounds', function (): void {
    [$sim, $request, $buffer] = edgeRequest(GPIOD_LINE_EDGE_BOTH);
    $sim->pullUp(2);
    nextEvent($request, $buffer);

    expect(gpiod_edge_event_buffer_get_event($buffer, 5))->toBeNull()
        ->and(gpiod_errno())->toBe(Errno::EINVAL->value);
});

test('enable_debounce_then_edge_detection', function (): void {
    $sim = sim(8);
    $settings = settings(['direction' => GPIOD_LINE_DIRECTION_INPUT, 'debounce_period_us' => 10]);
    $config = lines([2], $settings);
    $request = request(openChip($sim), $config);
    change($settings, ['edge_detection' => GPIOD_LINE_EDGE_BOTH]);
    addLines($config, [2], $settings);
    expect(gpiod_line_request_reconfigure_lines($request, $config))->toBe(0);

    $buffer = held(gpiod_edge_event_buffer_new(64));
    $pulse = $sim->pulseLater(2, 0.05);
    foreach ([GPIOD_EDGE_EVENT_RISING_EDGE, GPIOD_EDGE_EVENT_FALLING_EDGE] as $type) {
        expect(gpiod_edge_event_get_event_type(nextEvent($request, $buffer)))->toBe($type);
    }
    proc_close($pulse);
});
