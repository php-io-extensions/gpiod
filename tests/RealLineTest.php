<?php

declare(strict_types=1);

// One real line with nothing wired to it, named by GPIOD_LINE=/dev/gpiochip0,17. The chip's own
// pull resistors move it; only the last test drives it.

function realLine(): array
{
    $named = getenv('GPIOD_LINE');
    if ($named === false || $named === '') {
        test()->markTestSkipped('set GPIOD_LINE, such as /dev/gpiochip0,17, to a free line with nothing wired to it');
    }
    [$path, $offset] = explode(',', $named);
    $chip = held(gpiod_chip_open($path));
    if (gpiod_line_info_is_used(held(gpiod_chip_get_line_info($chip, (int) $offset)))) {
        throw new RuntimeException("{$named} is in use");
    }

    return [$chip, (int) $offset];
}

it('reads a real line through its pull resistors, and times the edges they make', function (): void {
    [$chip, $offset] = realLine();
    $settings = settings(['direction' => GPIOD_LINE_DIRECTION_INPUT, 'bias' => GPIOD_LINE_BIAS_PULL_DOWN, 'edge_detection' => GPIOD_LINE_EDGE_BOTH]);
    $config = lines([$offset], $settings);
    $request = request($chip, $config);
    $buffer = held(gpiod_edge_event_buffer_new(16));
    usleep(1000);
    expect(gpiod_line_request_get_value($request, $offset))->toBe(GPIOD_LINE_VALUE_INACTIVE);
    while (gpiod_line_request_wait_edge_events($request, 1_000_000) === 1) {
        gpiod_line_request_read_edge_events($request, $buffer, 16);
    }

    $before = hrtime(true);
    foreach ([
        [GPIOD_LINE_BIAS_PULL_UP, GPIOD_LINE_VALUE_ACTIVE, GPIOD_EDGE_EVENT_RISING_EDGE],
        [GPIOD_LINE_BIAS_PULL_DOWN, GPIOD_LINE_VALUE_INACTIVE, GPIOD_EDGE_EVENT_FALLING_EDGE],
    ] as [$bias, $value, $type]) {
        change($settings, ['bias' => $bias]);
        addLines($config, [$offset], $settings);
        expect(gpiod_line_request_reconfigure_lines($request, $config))->toBe(0);
        $event = nextEvent($request, $buffer);

        expect(gpiod_edge_event_get_event_type($event))->toBe($type)
            ->and(gpiod_edge_event_get_timestamp_ns($event))->toBeGreaterThan($before)->toBeLessThan(hrtime(true))
            ->and(gpiod_line_request_get_value($request, $offset))->toBe($value);
        $before = gpiod_edge_event_get_timestamp_ns($event);
    }
});

it('drives a real line high and low', function (): void {
    [$chip, $offset] = realLine();
    $config = lines([$offset], settings(['direction' => GPIOD_LINE_DIRECTION_OUTPUT]));
    $request = request($chip, $config);

    foreach ([GPIOD_LINE_VALUE_ACTIVE, GPIOD_LINE_VALUE_INACTIVE] as $value) {
        expect(gpiod_line_request_set_value($request, $offset, $value))->toBe(0)
            ->and(gpiod_line_request_get_value($request, $offset))->toBe($value);
    }

    // Hand the line back as an input: the kernel keeps a released line as it was.
    addLines($config, [$offset], settings(['direction' => GPIOD_LINE_DIRECTION_INPUT, 'bias' => GPIOD_LINE_BIAS_PULL_DOWN]));
    expect(gpiod_line_request_reconfigure_lines($request, $config))->toBe(0);
});
