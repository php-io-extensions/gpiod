<div align="center" id="header">

<h1>ext-gpiod</h1>

<h3>GPIO lines on Linux, through libgpiod 2.2, in PHP 8.4+</h3>

[![CI](https://img.shields.io/github/actions/workflow/status/php-io-extensions/gpiod/ci.yml?style=flat-square&label=CI)](https://github.com/php-io-extensions/gpiod/actions/workflows/ci.yml)
[![Packagist](https://img.shields.io/packagist/v/php-io-extensions/gpiod?style=flat-square)](https://packagist.org/packages/php-io-extensions/gpiod)
[![License](https://img.shields.io/github/license/php-io-extensions/gpiod?style=flat-square)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-linux-blue?style=flat-square&logo=linux&logoColor=white)](#requirements)

</div>

Every function in libgpiod's C API, one to one, under its C name: read a line, drive a line, set its pull resistor, and wait for edges that carry the kernel's nanosecond timestamp.

<b>The only problem?</b> Distributions disagree about libgpiod. Debian 13 ships 2.2, Ubuntu 24.04 ships 1.6, and the two have different APIs. So libgpiod 2.2.5 is compiled into this extension. A script that runs on a Raspberry Pi runs on a Jetson, with no library to install and none of the system's touched.

## Basic usage

Drive a line:

```php
$chip = gpiod_chip_open('/dev/gpiochip0');

$settings = gpiod_line_settings_new();
gpiod_line_settings_set_direction($settings, GPIOD_LINE_DIRECTION_OUTPUT);

$config = gpiod_line_config_new();
gpiod_line_config_add_line_settings($config, [17], 1, $settings);

$request = gpiod_chip_request_lines($chip, null, $config);
if (is_null($request)) {
    exit(posix_strerror(gpiod_errno()).PHP_EOL);
}

gpiod_line_request_set_value($request, 17, GPIOD_LINE_VALUE_ACTIVE);
gpiod_line_request_release($request);
```

Wait for a button, with its time in nanoseconds:

```php
gpiod_line_settings_set_direction($settings, GPIOD_LINE_DIRECTION_INPUT);
gpiod_line_settings_set_bias($settings, GPIOD_LINE_BIAS_PULL_UP);
gpiod_line_settings_set_edge_detection($settings, GPIOD_LINE_EDGE_FALLING);
gpiod_line_config_add_line_settings($config, [17], 1, $settings);
$request = gpiod_chip_request_lines($chip, null, $config);

$buffer = gpiod_edge_event_buffer_new(16);
if (gpiod_line_request_wait_edge_events($request, 5_000_000_000) === 1) {
    $count = gpiod_line_request_read_edge_events($request, $buffer, 16);
    for ($i = 0; $i < $count; $i++) {
        echo gpiod_edge_event_get_timestamp_ns(gpiod_edge_event_buffer_get_event($buffer, $i)), "\n";
    }
}
```

`gpiod_line_request_get_fd()` gives the descriptor to an event loop instead.

## Requirements

| | |
|---|---|
| OS | Linux 5.10 or newer |
| PHP | 8.4 or newer, NTS or ZTS |
| Library | none: libgpiod 2.2.5 is compiled in |

Your user needs access to `/dev/gpiochip*`: usually the `gpio` group.

## Installation

With [PIE](https://github.com/php/pie):

```bash
pie install php-io-extensions/gpiod
```

From a checkout:

```bash
sudo apt install build-essential linux-libc-dev php8.4-dev
bash install-debian-trixie.sh
```

Check it with `php --ri gpiod`.

## API

[`stubs/`](stubs) declares everything, [SUPPORT.md](SUPPORT.md) lists it, and [libgpiod's documentation](https://libgpiod.readthedocs.io/) describes each call. What PHP adds:

- **Errors.** A call that failed answers -1 or null, and `gpiod_errno()` says why.
- **Freeing.** As in C, you free what you made: `gpiod_chip_close()`, `gpiod_line_request_release()` and the `_free()` calls. Dropping the PHP object does not.
- **Events live in their buffer.** The next read overwrites them. `gpiod_edge_event_copy()` keeps one.
- **Arrays.** An out array is passed by reference and filled. An in array must hold as many elements as the count you give.

## Testing

```bash
composer install
sudo modprobe gpio-sim
sudo php -d memory_limit=128M vendor/bin/pest --ci
```

The suite ports libgpiod's own tests onto chips the kernel's gpio-sim module simulates, which needs root. Without it those tests skip. `GPIOD_LINE=/dev/gpiochip0,17` also tests a real line; name one with nothing wired to it.

## License

The extension is MIT. The bundled libgpiod is LGPL-2.1-or-later; see [`lib/libgpiod`](lib/libgpiod/README.md).
