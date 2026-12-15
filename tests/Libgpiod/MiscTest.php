<?php

// SPDX-License-Identifier: GPL-2.0-or-later
// Ported from libgpiod 2.2.5, tests/tests-misc.c and tests/tests-request-config.c: the same cases under the same names.

declare(strict_types=1);

test('is_gpiochip_bad and is_gpiochip_null_path', function (): void {
    expect(gpiod_is_gpiochip_device('/dev/null'))->toBeFalse()
        ->and(gpiod_is_gpiochip_device('/dev/nonexistent'))->toBeFalse()
        ->and(gpiod_is_gpiochip_device(null))->toBeFalse();
});

test('is_gpiochip_good', function (): void {
    expect(gpiod_is_gpiochip_device(sim()->path))->toBeTrue();
});

test('is_gpiochip_link_bad and is_gpiochip_link_good', function (): void {
    $link = sys_get_temp_dir().'/gpiod-test-link.'.getmypid();

    foreach (['/dev/null' => false, sim()->path => true] as $target => $is) {
        symlink($target, $link);
        $answer = gpiod_is_gpiochip_device($link);
        unlink($link);
        expect($answer)->toBe($is);
    }
});

test('version_string', function (): void {
    expect(gpiod_api_version())->toBe('2.2.5');
});

test('request-config default_config', function (): void {
    $config = held(gpiod_request_config_new());

    expect(gpiod_request_config_get_consumer($config))->toBeNull()
        ->and(gpiod_request_config_get_event_buffer_size($config))->toBe(0);
});

test('request-config set_consumer', function (): void {
    $config = held(gpiod_request_config_new());

    gpiod_request_config_set_consumer($config, 'foobar');
    expect(gpiod_request_config_get_consumer($config))->toBe('foobar');
    gpiod_request_config_set_consumer($config, null);
    expect(gpiod_request_config_get_consumer($config))->toBeNull();
});

test('request-config set_event_buffer_size', function (): void {
    $config = held(gpiod_request_config_new());
    gpiod_request_config_set_event_buffer_size($config, 128);

    expect(gpiod_request_config_get_event_buffer_size($config))->toBe(128);
});
