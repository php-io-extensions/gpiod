<?php

// SPDX-License-Identifier: GPL-2.0-or-later
// Ported from libgpiod 2.2.5, tests/tests-info-event.c: the same cases under the same names.

declare(strict_types=1);

test('watching_info_events_returns_line_info, try_offset_out_of_range, event_timeout', function (): void {
    $chip = openChip(sim(8));

    expect(gpiod_line_info_get_offset(held(gpiod_chip_watch_line_info($chip, 3))))->toBe(3)
        ->and(gpiod_chip_watch_line_info($chip, 10))->toBeNull()
        ->and(gpiod_errno())->toBe(Errno::EINVAL->value)
        ->and(gpiod_chip_wait_info_event($chip, 1_000_000))->toBe(0);
});

test('request_reconfigure_release_events and chip_fd_can_be_polled', function (): void {
    $sim = sim(8);
    $watcher = openChip($sim);
    expect(gpiod_line_info_is_used(held(gpiod_chip_watch_line_info($watcher, 3))))->toBeFalse();

    $request = gpiod_chip_request_lines(openChip($sim), null, lines([3]));
    gpiod_line_request_reconfigure_lines($request, lines([3], settings(['direction' => GPIOD_LINE_DIRECTION_OUTPUT])));
    gpiod_line_request_release($request);

    $stream = fopen('php://fd/'.gpiod_chip_get_fd($watcher), 'r');
    $read = [$stream];
    $write = $except = null;
    expect(stream_select($read, $write, $except, 1))->toBe(1);

    $last = 0;
    foreach ([
        [GPIOD_INFO_EVENT_LINE_REQUESTED, true, GPIOD_LINE_DIRECTION_INPUT],
        [GPIOD_INFO_EVENT_LINE_CONFIG_CHANGED, true, GPIOD_LINE_DIRECTION_OUTPUT],
        [GPIOD_INFO_EVENT_LINE_RELEASED, false, GPIOD_LINE_DIRECTION_OUTPUT],
    ] as [$type, $used, $direction]) {
        expect(gpiod_chip_wait_info_event($watcher, 1_000_000_000))->toBe(1);
        $event = held(gpiod_chip_read_info_event($watcher));
        $info = gpiod_info_event_get_line_info($event);
        $at = gpiod_info_event_get_timestamp_ns($event);

        expect(gpiod_info_event_get_event_type($event))->toBe($type)
            ->and(gpiod_line_info_get_offset($info))->toBe(3)
            ->and(gpiod_line_info_is_used($info))->toBe($used)
            ->and(gpiod_line_info_get_direction($info))->toBe($direction)
            ->and($at)->toBeGreaterThan($last);
        $last = $at;
    }
});

test('unwatch_and_check_that_no_events_are_generated', function (): void {
    $chip = openChip(sim(8));
    held(gpiod_chip_watch_line_info($chip, 3));
    $request = request($chip, lines([3]));

    expect(gpiod_chip_wait_info_event($chip, 100_000_000))->toBe(1);
    held(gpiod_chip_read_info_event($chip));
    expect(gpiod_chip_unwatch_line_info($chip, 3))->toBe(0);
    gpiod_line_request_release($request);
    expect(gpiod_chip_wait_info_event($chip, 100_000_000))->toBe(0);
});
