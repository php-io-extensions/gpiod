#ifndef PHPGD_RUNTIME_H
#define PHPGD_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include "php.h"
#include "php_gpiod.h"

#include <gpiod.h>

#include <errno.h>
#include <limits.h>
#include <stdint.h>

ZEND_BEGIN_MODULE_GLOBALS(gpiod)
	HashTable boxes; /* (native address, class) => zend_object*, live handles only, not refcounted */
	int last_errno;
ZEND_END_MODULE_GLOBALS(gpiod)

ZEND_EXTERN_MODULE_GLOBALS(gpiod)
#define PHPGD_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(gpiod, v)

typedef struct {
	void *ptr;         /* the native object; NULL once released, or from fromPointer(0) */
	const void *owner; /* the native object whose memory ptr lies in, or NULL when ptr is its own */
	zend_object std;
} phpgd_handle;

static zend_always_inline phpgd_handle *phpgd_handle_from(zend_object *obj)
{
	return (phpgd_handle *) ((char *) obj - offsetof(phpgd_handle, std));
}

/* Keeps errno for gpiod_errno() when a call answered failure. Directly after the native call. */
#define PHPGD_FAILED(failed) do { if (failed) { PHPGD_G(last_errno) = errno; } } while (0)

void phpgd_handle_setup(zend_class_entry *ce);

/* The PHP object holding ptr, or a new one of class ce. NULL ptr → null. */
void phpgd_box(zval *rv, void *ptr, zend_class_entry *ce);
/* The same for a pointer into owner's memory. It is cleared when owner is released. */
void phpgd_box_borrowed(zval *rv, void *ptr, zend_class_entry *ce, const void *owner);
void *phpgd_handle_ptr(zval *zv);
/* Whether the handle's memory belongs to another native object. */
bool phpgd_borrowed(zval *zv);
/* Clears the handle, and every handle borrowed from it, after libgpiod freed the object. */
void phpgd_released(zval *zv);

/* The native pointer of a handle parameter for a call that dereferences it. A ValueError when the
 * handle holds NULL; the caller checks EG(exception). */
void *phpgd_live(zval *zv, uint32_t arg_num);
/* The native pointer of a nullable handle parameter libgpiod itself checks for NULL. */
void *phpgd_optional(zval *zv);

bool phpgd_i32(zend_long value, uint32_t arg_num, int *out);
bool phpgd_u32(zend_long value, uint32_t arg_num, unsigned int *out);
bool phpgd_size(zend_long value, uint32_t arg_num, size_t *out);
/* A wait's int64_t nanoseconds from an int, or from a whole float: a 32-bit PHP int holds 2.1 seconds of them. */
bool phpgd_timeout_ns(zval *value, uint32_t arg_num, int64_t *out);

/* Copies the first count elements of a PHP array for a call that reads count of them. A null array
 * is a NULL pointer. False, with an exception, when the array is shorter or an element does not fit.
 * The caller frees *out with phpgd_free_array(). */
bool phpgd_offsets_in(zval *array, uint32_t arg_num, size_t count, unsigned int **out);
bool phpgd_values_in(zval *array, uint32_t arg_num, size_t count, enum gpiod_line_value **out);
void phpgd_free_array(void *array);

/* A ?array &$name parameter: dest is the reference itself, for the call to assign its list to. */
#define PHPGD_PARAM_ARRAY_OUT(dest) \
		Z_PARAM_ARRAY_EX2(dest, 1, 1, 0) \
		dest = _real_arg;

/* Writes count elements into a by-ref parameter. */
void phpgd_offsets_out(zval *ref, const unsigned int *offsets, size_t count);
void phpgd_values_out(zval *ref, const enum gpiod_line_value *values, size_t count);

/* A const char* libgpiod returned, copied into a PHP string, or null. */
void phpgd_return_string(zval *return_value, const char *s);

#ifdef PHPGD_PROBES
bool phpgd_probe_off(const char *id);
# define PHPGD_PROBE_OFF(id) phpgd_probe_off(id)
#else
# define PHPGD_PROBE_OFF(id) 0
#endif

/* __construct (private, empty), pointer() and fromPointer() for a handle class. fromPointer(0)
 * answers a handle that holds NULL. Any other address is trusted. */
#define PHPGD_HANDLE_METHODS(cls) \
	ZEND_METHOD(cls, __construct) { ZEND_PARSE_PARAMETERS_NONE(); } \
	ZEND_METHOD(cls, pointer) { ZEND_PARSE_PARAMETERS_NONE(); RETURN_LONG((zend_long) (uintptr_t) phpgd_handle_ptr(ZEND_THIS)); } \
	ZEND_METHOD(cls, fromPointer) { zend_long p; ZEND_PARSE_PARAMETERS_START(1, 1) Z_PARAM_LONG(p) ZEND_PARSE_PARAMETERS_END(); \
		if (p == 0) { object_init_ex(return_value, phpgd_ce_##cls); return; } \
		phpgd_box(return_value, (void *) (uintptr_t) p, phpgd_ce_##cls); }

extern zend_class_entry *phpgd_ce_gpiod_chip;
extern zend_class_entry *phpgd_ce_gpiod_chip_info;
extern zend_class_entry *phpgd_ce_gpiod_line_info;
extern zend_class_entry *phpgd_ce_gpiod_info_event;
extern zend_class_entry *phpgd_ce_gpiod_line_settings;
extern zend_class_entry *phpgd_ce_gpiod_line_config;
extern zend_class_entry *phpgd_ce_gpiod_request_config;
extern zend_class_entry *phpgd_ce_gpiod_line_request;
extern zend_class_entry *phpgd_ce_gpiod_edge_event;
extern zend_class_entry *phpgd_ce_gpiod_edge_event_buffer;

void phpgd_register_chip(void);
void phpgd_register_line_info(int module_number);
void phpgd_register_line_settings(int module_number);
void phpgd_register_config(void);
void phpgd_register_line_request(void);
void phpgd_register_edge_event(int module_number);

#endif
