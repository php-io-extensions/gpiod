<?php

declare(strict_types=1);

/** One simulated GPIO chip, made through configfs. Needs the gpio-sim module and root. */
final class GpioSim
{
    private static int $made = 0;

    /** The chip's device file, such as /dev/gpiochip2. */
    public readonly string $path;

    /** The chip's name, such as gpiochip2. */
    public readonly string $name;

    private readonly string $config;

    private readonly string $lines;

    /** @var list<string> directories in the order they were made */
    private array $directories = [];

    /**
     * @param  array<int, string>  $names
     * @param  array<int, array{string, string}>  $hogs
     */
    public function __construct(int $lines, ?string $label, array $names, array $hogs)
    {
        $this->config = '/sys/kernel/config/gpio-sim/php-gpiod-'.getmypid().'-'.self::$made++;
        $bank = "{$this->config}/bank0";
        $this->make($this->config);
        $this->make($bank);
        $this->write("{$bank}/num_lines", (string) $lines);
        if (! is_null($label)) {
            $this->write("{$bank}/label", $label);
        }
        foreach (array_unique([...array_keys($names), ...array_keys($hogs)]) as $offset) {
            $this->make("{$bank}/line{$offset}");
        }
        foreach ($names as $offset => $name) {
            $this->write("{$bank}/line{$offset}/name", $name);
        }
        foreach ($hogs as $offset => [$consumer, $direction]) {
            $this->make("{$bank}/line{$offset}/hog");
            $this->write("{$bank}/line{$offset}/hog/name", $consumer);
            $this->write("{$bank}/line{$offset}/hog/direction", $direction);
        }
        $this->write("{$this->config}/live", '1');

        $this->name = trim((string) file_get_contents("{$bank}/chip_name"));
        $this->path = "/dev/{$this->name}";
        $device = trim((string) file_get_contents("{$this->config}/dev_name"));
        $this->lines = "/sys/devices/platform/{$device}/{$this->name}";
    }

    public static function available(): bool
    {
        return is_dir('/sys/kernel/config/gpio-sim') && is_writable('/sys/kernel/config/gpio-sim');
    }

    /** The level on the simulated pin: 0 or 1. */
    public function value(int $offset): int
    {
        return (int) file_get_contents("{$this->lines}/sim_gpio{$offset}/value");
    }

    public function pullUp(int $offset): void
    {
        $this->write("{$this->lines}/sim_gpio{$offset}/pull", 'pull-up');
    }

    public function pullDown(int $offset): void
    {
        $this->write("{$this->lines}/sim_gpio{$offset}/pull", 'pull-down');
    }

    /**
     * Raises and then drops a line from another process, so this one can already be waiting.
     *
     * @return resource close it with proc_close()
     */
    public function pulseLater(int $offset, float $seconds)
    {
        $pull = escapeshellarg("{$this->lines}/sim_gpio{$offset}/pull");

        return proc_open("sleep {$seconds}; echo pull-up > {$pull}; sleep {$seconds}; echo pull-down > {$pull}", [], $pipes);
    }

    public function remove(): void
    {
        $this->write("{$this->config}/live", '0');
        foreach (array_reverse($this->directories) as $directory) {
            rmdir($directory);
        }
        $this->directories = [];
    }

    private function make(string $directory): void
    {
        if (! mkdir($directory)) {
            throw new RuntimeException("Could not make {$directory}");
        }
        $this->directories[] = $directory;
    }

    private function write(string $file, string $value): void
    {
        if (file_put_contents($file, $value) === false) {
            throw new RuntimeException("Could not write {$value} to {$file}");
        }
    }
}
