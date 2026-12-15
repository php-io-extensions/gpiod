#ifndef LIBGPIOD_CONFIG_H
#define LIBGPIOD_CONFIG_H

/* What upstream configure writes from AC_INIT(libgpiod, 2.2.5). gpiod_api_version() returns it. */
#define GPIOD_VERSION_STR "2.2.5"

#ifndef _GNU_SOURCE
# define _GNU_SOURCE 1
#endif

#endif
