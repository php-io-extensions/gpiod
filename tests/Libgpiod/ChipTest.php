<?php

// SPDX-License-Identifier: GPL-2.0-or-later
// Ported from libgpiod 2.2.5, tests/tests-chip.c and tests/tests-chip-info.c: the same cases under the same names.

declare(strict_types=1);

const CHIP_NAMES = [1 => 'foo', 2 => 'bar', 4 => 'baz', 5 => 'xyz'];

test('open_chip_good', function (): void {
    expect(gpiod_chip_get_fd(openChip(sim())))->toBeGreaterThanOrEqual(0);
});

test('open_chip refuses what is no GPIO chip', function (?string $path, Errno $errno): void {
    expect(gpiod_chip_open($path))->toBeNull()
        ->and(gpiod_errno())->toBe($errno->value);
})->with([
    'nonexistent' => ['/dev/nonexistent', Errno::ENOENT],
    'not_a_character_device' => ['/tmp', Errno::ENOTTY],
    'not_a_gpio_device' => ['/dev/null', Errno::ENODEV],
    'null_path' => [null, Errno::EINVAL],
]);

test('get_chip_path', function (): void {
    $sim = sim();

    expect(gpiod_chip_get_path(openChip($sim)))->toBe($sim->path);
});

test('find_line_bad', function (): void {
    expect(gpiod_chip_get_line_offset_from_name(openChip(sim(8, names: CHIP_NAMES)), 'nonexistent'))->toBe(-1)
        ->and(gpiod_errno())->toBe(Errno::ENOENT->value);
});

test('find_line_good', function (): void {
    expect(gpiod_chip_get_line_offset_from_name(openChip(sim(8, names: CHIP_NAMES)), 'baz'))->toBe(4);
});

test('find_line_duplicate', function (): void {
    $chip = openChip(sim(8, names: [1 => 'foo', 2 => 'baz', 4 => 'baz', 5 => 'xyz']));

    expect(gpiod_chip_get_line_offset_from_name($chip, 'baz'))->toBe(2);
});

test('find_line_non_standard_names', function (): void {
    $names = [1 => 'with whitespace', 2 => '[:-]chars', 3 => 'l', 6 => 'ALLCAPS'];
    $chip = openChip(sim(8, names: $names));

    foreach ($names as $offset => $name) {
        expect(gpiod_chip_get_line_offset_from_name($chip, $name))->toBe($offset);
    }
});

test('find_line_null_name', function (): void {
    expect(gpiod_chip_get_line_offset_from_name(openChip(sim()), null))->toBe(-1)
        ->and(gpiod_errno())->toBe(Errno::EINVAL->value);
});

test('get_chip_info_name, get_chip_info_label, get_num_lines', function (): void {
    $sim = sim(16, 'foobar');
    $info = held(gpiod_chip_get_info(openChip($sim)));

    expect(gpiod_chip_info_get_name($info))->toBe($sim->name)
        ->and(gpiod_chip_info_get_label($info))->toBe('foobar')
        ->and(gpiod_chip_info_get_num_lines($info))->toBe(16);
});
