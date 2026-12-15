<?php

declare(strict_types=1);

// Each kept refusal, with its check on and then off: off, the call ends the process.

beforeEach(fn () => requireProbeBuild());

function expectKept(string $code, string $site, string $message): void
{
    $kept = child($code);
    $off = child($code, $site);

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe("ValueError: {$message}")
        ->and($off['survived'])->toBeFalse()
        ->and($off['signal'])->toBeIn([PROBE_SIGABRT, PROBE_SIGSEGV]);
}

it('refuses a handle that holds NULL, which libgpiod asserts on', function (): void {
    expectKept('gpiod_chip_get_fd(gpiod_chip::fromPointer(0));', 'gpiod-null-handle',
        'gpiod_chip_get_fd(): Argument #1 ($chip) holds NULL: it was released, or made from address 0');
});

it('refuses to free an edge event inside its buffer, which the buffer frees again', function (): void {
    $path = var_export(sim(8)->path, true);

    expectKept(<<<PHP
        \$chip = gpiod_chip_open({$path});
        \$settings = gpiod_line_settings_new();
        gpiod_line_settings_set_edge_detection(\$settings, GPIOD_LINE_EDGE_BOTH);
        \$config = gpiod_line_config_new();
        gpiod_line_config_add_line_settings(\$config, [2], 1, \$settings);
        \$request = gpiod_chip_request_lines(\$chip, null, \$config);
        foreach ([GPIOD_LINE_BIAS_PULL_DOWN, GPIOD_LINE_BIAS_PULL_UP] as \$bias) {
            gpiod_line_settings_set_bias(\$settings, \$bias);
            gpiod_line_config_add_line_settings(\$config, [2], 1, \$settings);
            gpiod_line_request_reconfigure_lines(\$request, \$config);
            usleep(5000);
        }
        \$buffer = gpiod_edge_event_buffer_new(4);
        gpiod_line_request_read_edge_events(\$request, \$buffer, 4);
        gpiod_edge_event_free(gpiod_edge_event_buffer_get_event(\$buffer, 0));
        gpiod_edge_event_buffer_free(\$buffer);
        PHP, 'gpiod-edge-event-borrowed-free',
        'gpiod_edge_event_free(): Argument #1 ($event) is in its buffer\'s memory: gpiod_edge_event_buffer_free() frees it');
});

it('refuses to free a line info inside its info event, which frees it again', function (): void {
    $path = var_export(sim(8)->path, true);

    expectKept(<<<PHP
        \$chip = gpiod_chip_open({$path});
        gpiod_chip_watch_line_info(\$chip, 3);
        \$config = gpiod_line_config_new();
        gpiod_line_config_add_line_settings(\$config, [3], 1, null);
        gpiod_chip_request_lines(\$chip, null, \$config);
        \$event = gpiod_chip_read_info_event(\$chip);
        gpiod_line_info_free(gpiod_info_event_get_line_info(\$event));
        gpiod_info_event_free(\$event);
        PHP, 'gpiod-line-info-borrowed-free',
        'gpiod_line_info_free(): Argument #1 ($info) is in its info event\'s memory: gpiod_info_event_free() frees it');
});
