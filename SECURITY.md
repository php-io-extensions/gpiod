# Security Policy

## Supported versions

ext-gpiod is pre-1.0. No 0.x release receives security fixes or advisories; fixes land in the
next release line. Security support starts with 1.0.

| Version | Security fixes |
|---------|----------------|
| < 1.0   | No             |

## Reporting a vulnerability

Please don't open a public issue for a security problem.

Report it privately through GitHub: the **Report a vulnerability** button on the
[php-io-extensions/gpiod](https://github.com/php-io-extensions/gpiod) repository's **Security** tab.
If that isn't available, email **info@projectsaturnstudios.com**.

Include what you found, the affected version, your platform, PHP build (NTS or ZTS) and the
kernel version (`uname -r`), and the smallest PHP script that shows it. Reports are read
and weighed for the release line in development; before 1.0 there is no response-time commitment.

A defect in libgpiod itself belongs with [libgpiod](https://github.com/brgl/libgpiod); tell us too, since
this extension compiles its own copy.

## Security model

ext-gpiod passes what PHP gives it to libgpiod. The permissions on `/dev/gpiochip*` decide who may use a
line, and a line drives whatever is wired to it.

- **Addresses are trusted.** `fromPointer()` on a handle class takes a native address as an integer. Never
  take one from outside the program.
- **Released handles are refused.** A handle holds NULL once its object is freed, and so does an edge event
  or line info that lay in it.
