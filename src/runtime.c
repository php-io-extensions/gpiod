#include "runtime.h"

#include <stdlib.h>
#include <string.h>

typedef struct {
	void *ptr;
	zend_class_entry *ce;
} phpgd_box_key;

static zend_object_handlers phpgd_handlers;

zend_class_entry *phpgd_ce_gpiod_chip;
zend_class_entry *phpgd_ce_gpiod_chip_info;
zend_class_entry *phpgd_ce_gpiod_line_info;
zend_class_entry *phpgd_ce_gpiod_info_event;
zend_class_entry *phpgd_ce_gpiod_line_settings;
zend_class_entry *phpgd_ce_gpiod_line_config;
zend_class_entry *phpgd_ce_gpiod_request_config;
zend_class_entry *phpgd_ce_gpiod_line_request;
zend_class_entry *phpgd_ce_gpiod_edge_event;
zend_class_entry *phpgd_ce_gpiod_edge_event_buffer;

static zend_object *phpgd_create_object(zend_class_entry *ce)
{
	phpgd_handle *intern = zend_object_alloc(sizeof(phpgd_handle), ce);

	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->ptr = NULL;
	intern->owner = NULL;

	return &intern->std;
}

static void phpgd_forget(phpgd_handle *intern)
{
	phpgd_box_key key = { intern->ptr, intern->std.ce };

	if (intern->ptr != NULL
		&& zend_hash_str_find_ptr(&PHPGD_G(boxes), (const char *) &key, sizeof(key)) == &intern->std) {
		zend_hash_str_del(&PHPGD_G(boxes), (const char *) &key, sizeof(key));
	}
	intern->ptr = NULL;
	intern->owner = NULL;
}

static void phpgd_free_object(zend_object *object)
{
	phpgd_forget(phpgd_handle_from(object));
	zend_object_std_dtor(object);
}

void phpgd_handle_setup(zend_class_entry *ce)
{
	memcpy(&phpgd_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	phpgd_handlers.offset = offsetof(phpgd_handle, std);
	phpgd_handlers.free_obj = phpgd_free_object;
	phpgd_handlers.clone_obj = NULL;
	ce->create_object = phpgd_create_object;
	ce->default_object_handlers = &phpgd_handlers;
}

void phpgd_box_borrowed(zval *rv, void *ptr, zend_class_entry *ce, const void *owner)
{
	phpgd_box_key key = { ptr, ce };
	zend_object *existing;

	if (ptr == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	existing = zend_hash_str_find_ptr(&PHPGD_G(boxes), (const char *) &key, sizeof(key));
	if (existing != NULL) {
		ZVAL_OBJ_COPY(rv, existing);
	} else {
		object_init_ex(rv, ce);
		phpgd_handle_from(Z_OBJ_P(rv))->ptr = ptr;
		zend_hash_str_update_ptr(&PHPGD_G(boxes), (const char *) &key, sizeof(key), Z_OBJ_P(rv));
	}
	if (owner != NULL) {
		phpgd_handle_from(Z_OBJ_P(rv))->owner = owner;
	}
}

void phpgd_box(zval *rv, void *ptr, zend_class_entry *ce)
{
	phpgd_box_borrowed(rv, ptr, ce, NULL);
}

void *phpgd_handle_ptr(zval *zv)
{
	return phpgd_handle_from(Z_OBJ_P(zv))->ptr;
}

bool phpgd_borrowed(zval *zv)
{
	return phpgd_handle_from(Z_OBJ_P(zv))->owner != NULL;
}

void phpgd_released(zval *zv)
{
	phpgd_handle *intern = phpgd_handle_from(Z_OBJ_P(zv));
	const void *freed = intern->ptr;
	zend_object *obj;

	if (freed == NULL) {
		return;
	}
	ZEND_HASH_FOREACH_PTR(&PHPGD_G(boxes), obj) {
		phpgd_handle *borrowed = phpgd_handle_from(obj);

		if (borrowed->owner == freed) {
			phpgd_forget(borrowed);
		}
	} ZEND_HASH_FOREACH_END();
	phpgd_forget(intern);
}

void *phpgd_live(zval *zv, uint32_t arg_num)
{
	void *ptr = phpgd_handle_ptr(zv);

	if (!PHPGD_PROBE_OFF("gpiod-null-handle") && ptr == NULL) {
		zend_argument_value_error(arg_num, "holds NULL: it was released, or made from address 0"); /* binding:gpiod-null-handle */
	}
	return ptr;
}

void *phpgd_optional(zval *zv)
{
	return zv == NULL ? NULL : phpgd_handle_ptr(zv);
}

bool phpgd_i32(zend_long value, uint32_t arg_num, int *out)
{
	if (value < INT_MIN || value > INT_MAX) {
		zend_argument_value_error(arg_num, "must be between %d and %d", INT_MIN, INT_MAX);
		return false;
	}
	*out = (int) value;
	return true;
}

/* The PHP ints an unsigned int takes. Where a PHP int is 32 bits it holds every one by its bits. */
#if SIZEOF_ZEND_LONG > 4
# define PHPGD_UINT_FLOOR 0
# define PHPGD_UINT_CEILING ((zend_long) UINT_MAX)
#else
# define PHPGD_UINT_FLOOR ZEND_LONG_MIN
# define PHPGD_UINT_CEILING ZEND_LONG_MAX
#endif

bool phpgd_u32(zend_long value, uint32_t arg_num, unsigned int *out)
{
	if (value < PHPGD_UINT_FLOOR || value > PHPGD_UINT_CEILING) {
		zend_argument_value_error(arg_num, "must be between 0 and %u", UINT_MAX);
		return false;
	}
	*out = (unsigned int) value;
	return true;
}

bool phpgd_timeout_ns(zval *value, uint32_t arg_num, int64_t *out)
{
	double d;

	if (Z_TYPE_P(value) == IS_LONG) {
		*out = (int64_t) Z_LVAL_P(value);
		return true;
	}
	d = Z_DVAL_P(value);
	/* 2^63 is the first double past INT64_MAX, and -2^63 is INT64_MIN exactly. A NaN fails both comparisons. */
	if (!(d >= -9223372036854775808.0 && d < 9223372036854775808.0) || d != (double) (int64_t) d) {
		zend_argument_value_error(arg_num, "must be a whole number of nanoseconds that fits 64 bits");
		return false;
	}
	*out = (int64_t) d;
	return true;
}

bool phpgd_size(zend_long value, uint32_t arg_num, size_t *out)
{
	if (value < 0) {
		zend_argument_value_error(arg_num, "must be greater than or equal to 0");
		return false;
	}
	*out = (size_t) value;
	return true;
}

/* Checks an array libgpiod reads count elements of. */
static bool phpgd_array_holds(zval *array, uint32_t arg_num, size_t count)
{
	uint32_t held = zend_hash_num_elements(Z_ARRVAL_P(array));

	if (held < count) {
		zend_argument_value_error(arg_num, "must hold at least %zu elements, %u given", count, held);
		return false;
	}
	return true;
}

static bool phpgd_array_long(zval *element, uint32_t arg_num, zend_long min, zend_long max, zend_long *out)
{
	ZVAL_DEREF(element);
	if (Z_TYPE_P(element) != IS_LONG) {
		zend_argument_type_error(arg_num, "must hold elements of type int, %s given", zend_zval_type_name(element));
		return false;
	}
	if (Z_LVAL_P(element) < min || Z_LVAL_P(element) > max) {
		zend_argument_value_error(arg_num, "must hold elements between " ZEND_LONG_FMT " and " ZEND_LONG_FMT, min, max);
		return false;
	}
	*out = Z_LVAL_P(element);
	return true;
}

bool phpgd_offsets_in(zval *array, uint32_t arg_num, size_t count, unsigned int **out)
{
	zval *element;
	size_t i = 0;

	*out = NULL;
	if (array == NULL) {
		return true;
	}
	if (!phpgd_array_holds(array, arg_num, count)) {
		return false;
	}
	*out = safe_emalloc(count, sizeof(**out), sizeof(**out));
	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(array), element) {
		zend_long v;

		if (i == count) {
			break;
		}
		if (!phpgd_array_long(element, arg_num, PHPGD_UINT_FLOOR, PHPGD_UINT_CEILING, &v)) {
			phpgd_free_array(*out);
			*out = NULL;
			return false;
		}
		(*out)[i++] = (unsigned int) v;
	} ZEND_HASH_FOREACH_END();

	return true;
}

bool phpgd_values_in(zval *array, uint32_t arg_num, size_t count, enum gpiod_line_value **out)
{
	zval *element;
	size_t i = 0;

	*out = NULL;
	if (array == NULL) {
		return true;
	}
	if (!phpgd_array_holds(array, arg_num, count)) {
		return false;
	}
	*out = safe_emalloc(count, sizeof(**out), sizeof(**out));
	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(array), element) {
		zend_long v;

		if (i == count) {
			break;
		}
		if (!phpgd_array_long(element, arg_num, INT_MIN, INT_MAX, &v)) {
			phpgd_free_array(*out);
			*out = NULL;
			return false;
		}
		(*out)[i++] = (enum gpiod_line_value) v;
	} ZEND_HASH_FOREACH_END();

	return true;
}

void phpgd_free_array(void *array)
{
	if (array != NULL) {
		efree(array);
	}
}

void phpgd_offsets_out(zval *ref, const unsigned int *offsets, size_t count)
{
	zval list;

	array_init_size(&list, (uint32_t) count);
	for (size_t i = 0; i < count; i++) {
		add_next_index_long(&list, (zend_long) offsets[i]);
	}
	ZEND_TRY_ASSIGN_REF_TMP(ref, &list);
}

void phpgd_values_out(zval *ref, const enum gpiod_line_value *values, size_t count)
{
	zval list;

	array_init_size(&list, (uint32_t) count);
	for (size_t i = 0; i < count; i++) {
		add_next_index_long(&list, (zend_long) values[i]);
	}
	ZEND_TRY_ASSIGN_REF_TMP(ref, &list);
}

void phpgd_return_string(zval *return_value, const char *s)
{
	if (s == NULL) {
		ZVAL_NULL(return_value);
		return;
	}
	ZVAL_STRING(return_value, s);
}

#ifdef PHPGD_PROBES
bool phpgd_probe_off(const char *id)
{
	const char *off = getenv("PHPGD_PROBE_OFF");

	return off != NULL && strcmp(off, id) == 0;
}
#endif
