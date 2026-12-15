/*
 * gpiod: 1:1 bindings of libgpiod 2.2, which is compiled in. Functions, handles and constants
 * keep their C names. Dropping the last PHP reference does not free the native object.
 */

#include "runtime.h"
#include "ext/standard/info.h"

ZEND_DECLARE_MODULE_GLOBALS(gpiod)

static PHP_GINIT_FUNCTION(gpiod)
{
#if defined(COMPILE_DL_GPIOD) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	zend_hash_init(&gpiod_globals->boxes, 16, NULL, NULL, 1);
	gpiod_globals->last_errno = 0;
}

static PHP_GSHUTDOWN_FUNCTION(gpiod)
{
	zend_hash_destroy(&gpiod_globals->boxes);
}

PHP_MINIT_FUNCTION(gpiod)
{
#ifdef PHPGD_PROBES
	/* A probe build: env PHPGD_PROBE_OFF=<site id> turns that kept refusal off (tests/Probes). */
	REGISTER_BOOL_CONSTANT("PHPGD_PROBES", true, CONST_PERSISTENT);
#endif
	phpgd_register_chip();
	phpgd_register_line_info(module_number);
	phpgd_register_line_settings(module_number);
	phpgd_register_config();
	phpgd_register_line_request();
	phpgd_register_edge_event(module_number);

	return SUCCESS;
}

PHP_RINIT_FUNCTION(gpiod)
{
#if defined(COMPILE_DL_GPIOD) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	PHPGD_G(last_errno) = 0;
	return SUCCESS;
}

PHP_MINFO_FUNCTION(gpiod)
{
	php_info_print_table_start();
	php_info_print_table_row(2, "gpiod support", "enabled");
	php_info_print_table_row(2, "Version", PHP_GPIOD_VERSION);
	php_info_print_table_row(2, "libgpiod (compiled in)", gpiod_api_version());
	php_info_print_table_end();
}

zend_module_entry gpiod_module_entry = {
	STANDARD_MODULE_HEADER,
	"gpiod",
	NULL,
	PHP_MINIT(gpiod),
	NULL,
	PHP_RINIT(gpiod),
	NULL,
	PHP_MINFO(gpiod),
	PHP_GPIOD_VERSION,
	PHP_MODULE_GLOBALS(gpiod),
	PHP_GINIT(gpiod),
	PHP_GSHUTDOWN(gpiod),
	NULL,
	STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_GPIOD
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(gpiod)
#endif
