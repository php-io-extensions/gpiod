PHP_ARG_ENABLE([gpiod],
  [whether to enable gpiod support],
  [AS_HELP_STRING([--enable-gpiod], [Enable the libgpiod bindings])],
  [no])

PHP_ARG_ENABLE([gpiod-probes],
  [whether to build the gpiod probe switch],
  [AS_HELP_STRING([--enable-gpiod-probes],
    [Build the PHPGD_PROBE_OFF switch that tests/Probes drives: env PHPGD_PROBE_OFF=<site id> turns that kept refusal off. Never for a release build])],
  [no],
  [no])

if test "$PHP_GPIOD" != "no"; then
  if test "$PHP_GPIOD_PROBES" != "no"; then
    AC_DEFINE([PHPGD_PROBES], [1], [Kept refusal sites can be turned off through env PHPGD_PROBE_OFF])
  fi

  AC_CHECK_HEADERS([linux/const.h linux/ioctl.h linux/types.h],
    [],
    [AC_MSG_ERROR([a Linux kernel header is missing; install linux-libc-dev])])

  dnl libgpiod 2.2.5 is compiled in: Ubuntu 24.04 ships 1.6.3, a different API.
  dnl The version script keeps its symbols inside the module.
  if test "$ext_shared" = "yes"; then
    GPIOD_SHARED_LIBADD="$GPIOD_SHARED_LIBADD -Wl,--version-script=$abs_srcdir/gpiod.map"
  fi
  PHP_SUBST([GPIOD_SHARED_LIBADD])

  PHP_NEW_EXTENSION([gpiod],
    [src/gpiod.c src/runtime.c src/chip.c src/line_info.c src/line_settings.c src/config.c src/line_request.c src/edge_event.c \
     lib/libgpiod/lib/chip.c lib/libgpiod/lib/chip-info.c lib/libgpiod/lib/edge-event.c lib/libgpiod/lib/info-event.c \
     lib/libgpiod/lib/internal.c lib/libgpiod/lib/line-config.c lib/libgpiod/lib/line-info.c lib/libgpiod/lib/line-request.c \
     lib/libgpiod/lib/line-settings.c lib/libgpiod/lib/misc.c lib/libgpiod/lib/request-config.c],
    [$ext_shared],, [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1 -Wall -Wextra -include $ext_srcdir/lib/libgpiod/config.h -I$ext_srcdir/lib/libgpiod/include])
  PHP_ADD_BUILD_DIR([$ext_builddir/src $ext_builddir/lib/libgpiod/lib])
fi
