<?php

declare(strict_types=1);

it('gives one PHP object per native object, which holds NULL once it is freed', function (): void {
    $settings = gpiod_line_settings_new();
    expect(gpiod_line_settings::fromPointer($settings->pointer()))->toBe($settings);

    gpiod_line_settings_free($settings);
    expect($settings->pointer())->toBe(0)
        ->and(fn () => gpiod_line_settings_get_bias($settings))
        ->toThrow(ValueError::class, 'gpiod_line_settings_get_bias(): Argument #1 ($settings) holds NULL: it was released, or made from address 0');

    gpiod_line_settings_free($settings);
});

it('refuses an array shorter than the count libgpiod would read', function (): void {
    $config = held(gpiod_line_config_new());

    expect(fn () => gpiod_line_config_add_line_settings($config, [1, 2], 3, null))
        ->toThrow(ValueError::class, 'gpiod_line_config_add_line_settings(): Argument #2 ($offsets) must hold at least 3 elements, 2 given')
        ->and(fn () => gpiod_line_config_set_output_values($config, [1], 2))->toThrow(ValueError::class)
        ->and(fn () => gpiod_line_config_add_line_settings($config, ['1'], 1, null))->toThrow(TypeError::class)
        ->and(gpiod_line_config_get_num_configured_offsets($config))->toBe(0);

    if (PHP_INT_SIZE > 4) {
        expect(fn () => gpiod_line_config_add_line_settings($config, [-1], 1, null))->toThrow(ValueError::class)
            ->and(gpiod_line_config_get_num_configured_offsets($config))->toBe(0);

        return;
    }

    // A 32-bit PHP int holds an unsigned int by its bits, so -1 is offset 4294967295, which libgpiod takes.
    expect(gpiod_line_config_add_line_settings($config, [-1], 1, null))->toBe(0)
        ->and(gpiod_line_config_get_num_configured_offsets($config))->toBe(1);
});

it('wants a value for every requested line', function (): void {
    $request = request(openChip(sim(4)), lines([0, 1, 2], settings(['direction' => GPIOD_LINE_DIRECTION_OUTPUT])));

    expect(fn () => gpiod_line_request_set_values($request, [1, 0]))
        ->toThrow(ValueError::class, 'gpiod_line_request_set_values(): Argument #2 ($values) must hold at least 3 elements, 2 given');
});

it('keeps an edge event in its buffer: only the buffer frees it, and a copy outlives both', function (): void {
    $sim = sim(8);
    $request = request(openChip($sim), lines([2], settings(['edge_detection' => GPIOD_LINE_EDGE_BOTH])));
    $buffer = gpiod_edge_event_buffer_new(4);
    $sim->pullUp(2);
    $event = nextEvent($request, $buffer);
    $copy = held(gpiod_edge_event_copy($event));

    expect(fn () => gpiod_edge_event_free($event))
        ->toThrow(ValueError::class, 'gpiod_edge_event_free(): Argument #1 ($event) is in its buffer\'s memory: gpiod_edge_event_buffer_free() frees it');

    gpiod_edge_event_buffer_free($buffer);
    expect($event->pointer())->toBe(0)
        ->and(fn () => gpiod_edge_event_get_line_offset($event))->toThrow(ValueError::class)
        ->and(gpiod_edge_event_get_line_offset($copy))->toBe(2);
});

it('keeps a line info in its info event: only the event frees it', function (): void {
    $chip = openChip(sim(8));
    held(gpiod_chip_watch_line_info($chip, 3));
    request($chip, lines([3]));
    $event = gpiod_chip_read_info_event($chip);
    $info = gpiod_info_event_get_line_info($event);

    expect(fn () => gpiod_line_info_free($info))->toThrow(ValueError::class);

    gpiod_info_event_free($event);
    expect($info->pointer())->toBe(0);
});

it('fills an array, and takes nothing else in its place', function (): void {
    $config = held(gpiod_line_config_new());
    gpiod_line_config_add_line_settings($config, [3, 5], 2, null);
    $text = 'not a list';

    expect(gpiod_line_config_get_configured_offsets($config, $offsets, 8))->toBe(2)
        ->and($offsets)->toBe([3, 5])
        ->and(fn () => gpiod_line_config_get_configured_offsets($config, $text, 8))->toThrow(TypeError::class, 'must be of type ?array, string given');
});

it('takes a wait timeout as an int or a whole float, and refuses any other float', function (): void {
    $chip = gpiod_chip::fromPointer(0);
    $request = gpiod_line_request::fromPointer(0);

    // The timeout is read before the handle, so a call that gets as far as the handle took its timeout.
    expect(fn () => gpiod_chip_wait_info_event($chip, 5_000_000_000.0))->toThrow(ValueError::class, 'Argument #1 ($chip) holds NULL')
        ->and(fn () => gpiod_chip_wait_info_event($chip, 0))->toThrow(ValueError::class, 'Argument #1 ($chip) holds NULL')
        ->and(fn () => gpiod_line_request_wait_edge_events($request, -1.0))->toThrow(ValueError::class, 'Argument #1 ($request) holds NULL')
        ->and(fn () => gpiod_chip_wait_info_event($chip, 0.5))->toThrow(ValueError::class, 'Argument #2 ($timeout_ns) must be a whole number of nanoseconds that fits 64 bits')
        ->and(fn () => gpiod_chip_wait_info_event($chip, NAN))->toThrow(ValueError::class, 'Argument #2 ($timeout_ns)')
        ->and(fn () => gpiod_line_request_wait_edge_events($request, 2.0 ** 63))->toThrow(ValueError::class, 'Argument #2 ($timeout_ns)');
});
