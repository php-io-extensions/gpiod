#include "runtime.h"
#include "../stubs/line_request_arginfo.h"

PHPGD_HANDLE_METHODS(gpiod_line_request)

void phpgd_register_line_request(void)
{
	phpgd_ce_gpiod_line_request = register_class_gpiod_line_request();
	phpgd_handle_setup(phpgd_ce_gpiod_line_request);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

ZEND_FUNCTION(gpiod_line_request_release)
{
	zval *request_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in gpiod_line_request_release. */
	gpiod_line_request_release(phpgd_handle_ptr(request_zv));
	phpgd_released(request_zv);
}

ZEND_FUNCTION(gpiod_line_request_get_chip_name)
{
	zval *request_zv;
	struct gpiod_line_request *request;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
	ZEND_PARSE_PARAMETERS_END();

	request = phpgd_live(request_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpgd_return_string(return_value, gpiod_line_request_get_chip_name(request));
}

ZEND_FUNCTION(gpiod_line_request_get_num_requested_lines)
{
	zval *request_zv;
	struct gpiod_line_request *request;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
	ZEND_PARSE_PARAMETERS_END();

	request = phpgd_live(request_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_request_get_num_requested_lines(request));
}

ZEND_FUNCTION(gpiod_line_request_get_requested_offsets)
{
	zval *request_zv, *offsets_zv;
	struct gpiod_line_request *request;
	zend_long max_offsets_zl;
	size_t max_offsets, num_offsets;
	unsigned int *offsets;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
		PHPGD_PARAM_ARRAY_OUT(offsets_zv)
		Z_PARAM_LONG(max_offsets_zl)
	ZEND_PARSE_PARAMETERS_END();

	request = phpgd_live(request_zv, 1);
	if (EG(exception) || !phpgd_size(max_offsets_zl, 3, &max_offsets)) {
		RETURN_THROWS();
	}
	/* libgpiod writes no more than it holds, whatever max_offsets says. */
	offsets = safe_emalloc(gpiod_line_request_get_num_requested_lines(request), sizeof(*offsets), sizeof(*offsets));
	num_offsets = gpiod_line_request_get_requested_offsets(request, offsets, max_offsets);
	phpgd_offsets_out(offsets_zv, offsets, num_offsets);
	phpgd_free_array(offsets);
	RETURN_LONG((zend_long) num_offsets);
}

ZEND_FUNCTION(gpiod_line_request_get_value)
{
	zval *request_zv;
	struct gpiod_line_request *request;
	zend_long offset_zl;
	unsigned int offset;
	int result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
		Z_PARAM_LONG(offset_zl)
	ZEND_PARSE_PARAMETERS_END();

	request = phpgd_live(request_zv, 1);
	if (EG(exception) || !phpgd_u32(offset_zl, 2, &offset)) {
		RETURN_THROWS();
	}
	result = gpiod_line_request_get_value(request, offset);
	PHPGD_FAILED(result == GPIOD_LINE_VALUE_ERROR);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_request_get_values_subset)
{
	zval *request_zv, *offsets_zv, *values_zv;
	struct gpiod_line_request *request;
	zend_long num_values_zl;
	size_t num_values;
	unsigned int *offsets;
	enum gpiod_line_value *values;
	int result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
		Z_PARAM_LONG(num_values_zl)
		Z_PARAM_ARRAY_OR_NULL(offsets_zv)
		PHPGD_PARAM_ARRAY_OUT(values_zv)
	ZEND_PARSE_PARAMETERS_END();

	request = phpgd_live(request_zv, 1);
	if (EG(exception) || !phpgd_size(num_values_zl, 2, &num_values)
		|| !phpgd_offsets_in(offsets_zv, 3, num_values, &offsets)) {
		RETURN_THROWS();
	}
	values = safe_emalloc(num_values, sizeof(*values), sizeof(*values));
	result = gpiod_line_request_get_values_subset(request, num_values, offsets, values);
	PHPGD_FAILED(result < 0);
	if (result == 0) {
		phpgd_values_out(values_zv, values, num_values);
	}
	phpgd_free_array(values);
	phpgd_free_array(offsets);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_request_get_values)
{
	zval *request_zv, *values_zv;
	struct gpiod_line_request *request;
	enum gpiod_line_value *values;
	size_t num_lines;
	int result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
		PHPGD_PARAM_ARRAY_OUT(values_zv)
	ZEND_PARSE_PARAMETERS_END();

	request = phpgd_live(request_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	num_lines = gpiod_line_request_get_num_requested_lines(request);
	values = safe_emalloc(num_lines, sizeof(*values), sizeof(*values));
	result = gpiod_line_request_get_values(request, values);
	PHPGD_FAILED(result < 0);
	if (result == 0) {
		phpgd_values_out(values_zv, values, num_lines);
	}
	phpgd_free_array(values);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_request_set_value)
{
	zval *request_zv;
	struct gpiod_line_request *request;
	zend_long offset_zl, value_zl;
	unsigned int offset;
	int value, result;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
		Z_PARAM_LONG(offset_zl)
		Z_PARAM_LONG(value_zl)
	ZEND_PARSE_PARAMETERS_END();

	request = phpgd_live(request_zv, 1);
	if (EG(exception) || !phpgd_u32(offset_zl, 2, &offset) || !phpgd_i32(value_zl, 3, &value)) {
		RETURN_THROWS();
	}
	result = gpiod_line_request_set_value(request, offset, (enum gpiod_line_value) value);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_request_set_values_subset)
{
	zval *request_zv, *offsets_zv, *values_zv;
	struct gpiod_line_request *request;
	zend_long num_values_zl;
	size_t num_values;
	unsigned int *offsets;
	enum gpiod_line_value *values;
	int result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
		Z_PARAM_LONG(num_values_zl)
		Z_PARAM_ARRAY_OR_NULL(offsets_zv)
		Z_PARAM_ARRAY_OR_NULL(values_zv)
	ZEND_PARSE_PARAMETERS_END();

	request = phpgd_live(request_zv, 1);
	if (EG(exception) || !phpgd_size(num_values_zl, 2, &num_values)
		|| !phpgd_offsets_in(offsets_zv, 3, num_values, &offsets)) {
		RETURN_THROWS();
	}
	if (!phpgd_values_in(values_zv, 4, num_values, &values)) {
		phpgd_free_array(offsets);
		RETURN_THROWS();
	}
	result = gpiod_line_request_set_values_subset(request, num_values, offsets, values);
	PHPGD_FAILED(result < 0);
	phpgd_free_array(values);
	phpgd_free_array(offsets);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_request_set_values)
{
	zval *request_zv, *values_zv;
	struct gpiod_line_request *request;
	enum gpiod_line_value *values;
	int result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
		Z_PARAM_ARRAY_OR_NULL(values_zv)
	ZEND_PARSE_PARAMETERS_END();

	request = phpgd_live(request_zv, 1);
	/* libgpiod reads one value per requested line. */
	if (EG(exception)
		|| !phpgd_values_in(values_zv, 2, gpiod_line_request_get_num_requested_lines(request), &values)) {
		RETURN_THROWS();
	}
	result = gpiod_line_request_set_values(request, values);
	PHPGD_FAILED(result < 0);
	phpgd_free_array(values);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_request_reconfigure_lines)
{
	zval *request_zv, *config_zv;
	struct gpiod_line_request *request;
	struct gpiod_line_config *config;
	int result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(config_zv, phpgd_ce_gpiod_line_config)
	ZEND_PARSE_PARAMETERS_END();

	request = phpgd_live(request_zv, 1);
	config = phpgd_optional(config_zv);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = gpiod_line_request_reconfigure_lines(request, config);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_request_get_fd)
{
	zval *request_zv;
	struct gpiod_line_request *request;
	int result;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
	ZEND_PARSE_PARAMETERS_END();

	request = phpgd_live(request_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = gpiod_line_request_get_fd(request);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_request_wait_edge_events)
{
	zval *request_zv;
	struct gpiod_line_request *request;
	zval *timeout_zv;
	int64_t timeout_ns;
	int result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
		Z_PARAM_NUMBER(timeout_zv)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpgd_timeout_ns(timeout_zv, 2, &timeout_ns)) {
		RETURN_THROWS();
	}
	request = phpgd_live(request_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = gpiod_line_request_wait_edge_events(request, timeout_ns);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_request_read_edge_events)
{
	zval *request_zv, *buffer_zv;
	struct gpiod_line_request *request;
	struct gpiod_edge_event_buffer *buffer;
	zend_long max_events_zl;
	size_t max_events;
	int result;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(request_zv, phpgd_ce_gpiod_line_request)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(buffer_zv, phpgd_ce_gpiod_edge_event_buffer)
		Z_PARAM_LONG(max_events_zl)
	ZEND_PARSE_PARAMETERS_END();

	request = phpgd_live(request_zv, 1);
	buffer = phpgd_optional(buffer_zv);
	if (EG(exception) || !phpgd_size(max_events_zl, 3, &max_events)) {
		RETURN_THROWS();
	}
	result = gpiod_line_request_read_edge_events(request, buffer, max_events);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}
