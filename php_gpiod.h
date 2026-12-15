#ifndef PHP_GPIOD_H
#define PHP_GPIOD_H

extern zend_module_entry gpiod_module_entry;
#define phpext_gpiod_ptr &gpiod_module_entry

#define PHP_GPIOD_VERSION "0.11.0"

#if defined(ZTS) && defined(COMPILE_DL_GPIOD)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif
