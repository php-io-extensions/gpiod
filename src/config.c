#include "runtime.h"
#include "../stubs/config_arginfo.h"

PHPGD_HANDLE_METHODS(gpiod_line_config)
PHPGD_HANDLE_METHODS(gpiod_request_config)

void phpgd_register_config(void)
{
	phpgd_ce_gpiod_line_config = register_class_gpiod_line_config();
	phpgd_handle_setup(phpgd_ce_gpiod_line_config);
	phpgd_ce_gpiod_request_config = register_class_gpiod_request_config();
	phpgd_handle_setup(phpgd_ce_gpiod_request_config);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

ZEND_FUNCTION(gpiod_line_config_new)
{
	ZEND_PARSE_PARAMETERS_NONE();

	struct gpiod_line_config *result;
	result = gpiod_line_config_new();
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_line_config);
}

ZEND_FUNCTION(gpiod_line_config_free)
{
	zval *config_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(config_zv, phpgd_ce_gpiod_line_config)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in gpiod_line_config_free. */
	gpiod_line_config_free(phpgd_handle_ptr(config_zv));
	phpgd_released(config_zv);
}

ZEND_FUNCTION(gpiod_line_config_reset)
{
	zval *config_zv;
	struct gpiod_line_config *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(config_zv, phpgd_ce_gpiod_line_config)
	ZEND_PARSE_PARAMETERS_END();

	config = phpgd_live(config_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	gpiod_line_config_reset(config);
}

ZEND_FUNCTION(gpiod_line_config_add_line_settings)
{
	zval *config_zv, *offsets_zv, *settings_zv;
	struct gpiod_line_config *config;
	zend_long num_offsets_zl;
	size_t num_offsets;
	unsigned int *offsets;
	int result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(config_zv, phpgd_ce_gpiod_line_config)
		Z_PARAM_ARRAY_OR_NULL(offsets_zv)
		Z_PARAM_LONG(num_offsets_zl)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(settings_zv, phpgd_ce_gpiod_line_settings)
	ZEND_PARSE_PARAMETERS_END();

	config = phpgd_live(config_zv, 1);
	if (EG(exception) || !phpgd_size(num_offsets_zl, 3, &num_offsets)
		|| !phpgd_offsets_in(offsets_zv, 2, num_offsets, &offsets)) {
		RETURN_THROWS();
	}
	result = gpiod_line_config_add_line_settings(config, offsets, num_offsets, phpgd_optional(settings_zv));
	PHPGD_FAILED(result < 0);
	phpgd_free_array(offsets);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_config_get_line_settings)
{
	zval *config_zv;
	struct gpiod_line_config *config;
	zend_long offset_zl;
	unsigned int offset;
	struct gpiod_line_settings *result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(config_zv, phpgd_ce_gpiod_line_config)
		Z_PARAM_LONG(offset_zl)
	ZEND_PARSE_PARAMETERS_END();

	config = phpgd_live(config_zv, 1);
	if (EG(exception) || !phpgd_u32(offset_zl, 2, &offset)) {
		RETURN_THROWS();
	}
	result = gpiod_line_config_get_line_settings(config, offset);
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_line_settings);
}

ZEND_FUNCTION(gpiod_line_config_set_output_values)
{
	zval *config_zv, *values_zv;
	struct gpiod_line_config *config;
	zend_long num_values_zl;
	size_t num_values;
	enum gpiod_line_value *values;
	int result;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(config_zv, phpgd_ce_gpiod_line_config)
		Z_PARAM_ARRAY_OR_NULL(values_zv)
		Z_PARAM_LONG(num_values_zl)
	ZEND_PARSE_PARAMETERS_END();

	config = phpgd_live(config_zv, 1);
	if (EG(exception) || !phpgd_size(num_values_zl, 3, &num_values)
		|| !phpgd_values_in(values_zv, 2, num_values, &values)) {
		RETURN_THROWS();
	}
	result = gpiod_line_config_set_output_values(config, values, num_values);
	PHPGD_FAILED(result < 0);
	phpgd_free_array(values);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_config_get_num_configured_offsets)
{
	zval *config_zv;
	struct gpiod_line_config *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(config_zv, phpgd_ce_gpiod_line_config)
	ZEND_PARSE_PARAMETERS_END();

	config = phpgd_live(config_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_config_get_num_configured_offsets(config));
}

ZEND_FUNCTION(gpiod_line_config_get_configured_offsets)
{
	zval *config_zv, *offsets_zv;
	struct gpiod_line_config *config;
	zend_long max_offsets_zl;
	size_t max_offsets, num_offsets;
	unsigned int *offsets;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(config_zv, phpgd_ce_gpiod_line_config)
		PHPGD_PARAM_ARRAY_OUT(offsets_zv)
		Z_PARAM_LONG(max_offsets_zl)
	ZEND_PARSE_PARAMETERS_END();

	config = phpgd_live(config_zv, 1);
	if (EG(exception) || !phpgd_size(max_offsets_zl, 3, &max_offsets)) {
		RETURN_THROWS();
	}
	/* libgpiod writes no more than it holds, whatever max_offsets says. */
	offsets = safe_emalloc(gpiod_line_config_get_num_configured_offsets(config), sizeof(*offsets), sizeof(*offsets));
	num_offsets = gpiod_line_config_get_configured_offsets(config, offsets, max_offsets);
	phpgd_offsets_out(offsets_zv, offsets, num_offsets);
	phpgd_free_array(offsets);
	RETURN_LONG((zend_long) num_offsets);
}

ZEND_FUNCTION(gpiod_request_config_new)
{
	ZEND_PARSE_PARAMETERS_NONE();

	struct gpiod_request_config *result;
	result = gpiod_request_config_new();
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_request_config);
}

ZEND_FUNCTION(gpiod_request_config_free)
{
	zval *config_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(config_zv, phpgd_ce_gpiod_request_config)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in gpiod_request_config_free. */
	gpiod_request_config_free(phpgd_handle_ptr(config_zv));
	phpgd_released(config_zv);
}

ZEND_FUNCTION(gpiod_request_config_set_consumer)
{
	zval *config_zv;
	struct gpiod_request_config *config;
	char *consumer;
	size_t consumer_len;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(config_zv, phpgd_ce_gpiod_request_config)
		Z_PARAM_STRING_OR_NULL(consumer, consumer_len)
	ZEND_PARSE_PARAMETERS_END();

	config = phpgd_live(config_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	gpiod_request_config_set_consumer(config, consumer);
}

ZEND_FUNCTION(gpiod_request_config_get_consumer)
{
	zval *config_zv;
	struct gpiod_request_config *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(config_zv, phpgd_ce_gpiod_request_config)
	ZEND_PARSE_PARAMETERS_END();

	config = phpgd_live(config_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpgd_return_string(return_value, gpiod_request_config_get_consumer(config));
}

ZEND_FUNCTION(gpiod_request_config_set_event_buffer_size)
{
	zval *config_zv;
	struct gpiod_request_config *config;
	zend_long event_buffer_size_zl;
	size_t event_buffer_size;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(config_zv, phpgd_ce_gpiod_request_config)
		Z_PARAM_LONG(event_buffer_size_zl)
	ZEND_PARSE_PARAMETERS_END();

	config = phpgd_live(config_zv, 1);
	if (EG(exception) || !phpgd_size(event_buffer_size_zl, 2, &event_buffer_size)) {
		RETURN_THROWS();
	}
	gpiod_request_config_set_event_buffer_size(config, event_buffer_size);
}

ZEND_FUNCTION(gpiod_request_config_get_event_buffer_size)
{
	zval *config_zv;
	struct gpiod_request_config *config;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(config_zv, phpgd_ce_gpiod_request_config)
	ZEND_PARSE_PARAMETERS_END();

	config = phpgd_live(config_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_request_config_get_event_buffer_size(config));
}
