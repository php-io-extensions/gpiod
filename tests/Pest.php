<?php

declare(strict_types=1);

if (! extension_loaded('gpiod')) {
    throw new RuntimeException('The gpiod extension is not loaded; run bash install-debian-trixie.sh');
}

require_once __DIR__.'/GpioSim.php';

/** The Linux errno values the tests compare gpiod_errno() with. */
enum Errno: int
{
    case ENOENT = 2;
    case E2BIG = 7;
    case ENODEV = 19;
    case EINVAL = 22;
    case ENOTTY = 25;
    case EOPNOTSUPP = 95;
}

const PROBE_SIGABRT = 6;
const PROBE_SIGSEGV = 11;

/** Frees native objects and simulated chips when the test ends, the newest first. */
final class Held
{
    /** @var list<object> */
    private static array $held = [];

    public static function add(object $object): void
    {
        self::$held[] = $object;
    }

    public static function free(): void
    {
        foreach (array_reverse(self::$held) as $object) {
            match ($object::class) {
                GpioSim::class => $object->remove(),
                gpiod_chip::class => gpiod_chip_close($object),
                gpiod_chip_info::class => gpiod_chip_info_free($object),
                gpiod_line_info::class => gpiod_line_info_free($object),
                gpiod_info_event::class => gpiod_info_event_free($object),
                gpiod_line_settings::class => gpiod_line_settings_free($object),
                gpiod_line_config::class => gpiod_line_config_free($object),
                gpiod_request_config::class => gpiod_request_config_free($object),
                gpiod_line_request::class => gpiod_line_request_release($object),
                gpiod_edge_event::class => gpiod_edge_event_free($object),
                gpiod_edge_event_buffer::class => gpiod_edge_event_buffer_free($object),
            };
        }
        self::$held = [];
    }
}

pest()->afterEach(fn () => Held::free())->in(__DIR__);

/** Checks that a call answered an object, and frees it when the test ends. */
function held(?object $object): object
{
    expect($object)->not->toBeNull('the call answered null, errno '.gpiod_errno());
    Held::add($object);

    return $object;
}

/**
 * A simulated chip, or a skipped test where the kernel has no gpio-sim.
 *
 * @param  array<int, string>  $names  line names by offset
 * @param  array<int, array{string, string}>  $hogs  [consumer, direction] by offset
 */
function sim(int $lines = 1, ?string $label = null, array $names = [], array $hogs = []): GpioSim
{
    if (! GpioSim::available()) {
        test()->markTestSkipped('needs gpio-sim and root: sudo modprobe gpio-sim, then run the suite with sudo');
    }

    return held(new GpioSim($lines, $label, $names, $hogs));
}

function openChip(GpioSim $sim): gpiod_chip
{
    return held(gpiod_chip_open($sim->path));
}

/** @param array<string, int|bool> $set setter name (without its prefix) => value */
function settings(array $set = []): gpiod_line_settings
{
    $settings = held(gpiod_line_settings_new());
    change($settings, $set);

    return $settings;
}

/** @param array<string, int|bool> $set */
function change(gpiod_line_settings $settings, array $set): void
{
    foreach ($set as $name => $value) {
        $result = ('gpiod_line_settings_set_'.$name)($settings, $value);
        expect($result ?? 0)->toBe(0);
    }
}

/** @param list<int> $offsets */
function addLines(gpiod_line_config $config, array $offsets, ?gpiod_line_settings $settings = null): void
{
    expect(gpiod_line_config_add_line_settings($config, $offsets, count($offsets), $settings))->toBe(0);
}

/** @param list<int> $offsets */
function lines(array $offsets, ?gpiod_line_settings $settings = null): gpiod_line_config
{
    $config = held(gpiod_line_config_new());
    addLines($config, $offsets, $settings);

    return $config;
}

function request(gpiod_chip $chip, gpiod_line_config $config, ?gpiod_request_config $options = null): gpiod_line_request
{
    return held(gpiod_chip_request_lines($chip, $options, $config));
}

/** Waits for one edge event, reads it, and answers it. It belongs to $buffer. */
function nextEvent(gpiod_line_request $request, gpiod_edge_event_buffer $buffer): gpiod_edge_event
{
    expect(gpiod_line_request_wait_edge_events($request, 1_000_000_000))->toBe(1)
        ->and(gpiod_line_request_read_edge_events($request, $buffer, 1))->toBe(1)
        ->and(gpiod_edge_event_buffer_get_num_events($buffer))->toBe(1);

    return gpiod_edge_event_buffer_get_event($buffer, 0);
}

/** Skips a tests/Probes test unless ext-gpiod is a probe build (--enable-gpiod-probes). */
function requireProbeBuild(): void
{
    if (! defined('PHPGD_PROBES')) {
        test()->markTestSkipped('ext-gpiod is not a probe build (configure --enable-gpiod-probes): PHPGD_PROBES is undefined');
    }
}

/** Absolute path of the gpiod.so this process loaded. */
function gpiodSo(): string
{
    if (preg_match('#\s(/\S*gpiod\.so)$#m', (string) file_get_contents('/proc/self/maps'), $match) === 1) {
        return $match[1];
    }

    throw new RuntimeException('gpiod.so is not in /proc/self/maps');
}

/**
 * Runs $code in a child PHP with the same gpiod.so. $siteOff names the kept refusal to turn off, on a
 * probe build; null keeps every one.
 *
 * @return array{signal: ?int, threw: ?string, survived: bool, stderr: string}
 */
function child(string $code, ?string $siteOff = null): array
{
    $script = <<<PHP
    <?php
    declare(strict_types=1);
    try {
    {$code}
    } catch (Throwable \$t) {
        echo "REFUSED ", get_class(\$t), ': ', \$t->getMessage(), "\\n";
    }
    echo "SURVIVED\\n";
    PHP;

    $file = tempnam(sys_get_temp_dir(), 'gpiod-child');
    file_put_contents($file, $script);

    $env = getenv();
    unset($env['PHPGD_PROBE_OFF']);
    if (! is_null($siteOff)) {
        $env['PHPGD_PROBE_OFF'] = $siteOff;
    }

    $process = proc_open([PHP_BINARY, '-n', '-d', 'extension='.gpiodSo(), $file],
        [0 => ['file', '/dev/null', 'r'], 1 => ['pipe', 'w'], 2 => ['pipe', 'w']], $pipes, null, $env);
    $stdout = (string) stream_get_contents($pipes[1]);
    $stderr = (string) stream_get_contents($pipes[2]);
    while (($status = proc_get_status($process))['running']) {
        usleep(10_000);
    }
    proc_close($process);
    unlink($file);

    return [
        'signal' => $status['signaled'] ? $status['termsig'] : null,
        'threw' => preg_match('/^REFUSED (.*)$/m', $stdout, $m) === 1 ? $m[1] : null,
        'survived' => str_contains($stdout, "SURVIVED\n"),
        'stderr' => $stderr,
    ];
}
