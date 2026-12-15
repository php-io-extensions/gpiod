#include "runtime.h"
#include "../stubs/line_info_arginfo.h"

PHPGD_HANDLE_METHODS(gpiod_line_info)
PHPGD_HANDLE_METHODS(gpiod_info_event)

void phpgd_register_line_info(int module_number)
{
	register_line_info_symbols(module_number);
	phpgd_ce_gpiod_line_info = register_class_gpiod_line_info();
	phpgd_handle_setup(phpgd_ce_gpiod_line_info);
	phpgd_ce_gpiod_info_event = register_class_gpiod_info_event();
	phpgd_handle_setup(phpgd_ce_gpiod_info_event);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

ZEND_FUNCTION(gpiod_line_info_free)
{
	zval *info_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	if (!PHPGD_PROBE_OFF("gpiod-line-info-borrowed-free") && phpgd_borrowed(info_zv)) {
		zend_argument_value_error(1, "is in its info event's memory: gpiod_info_event_free() frees it"); /* binding:gpiod-line-info-borrowed-free */
		RETURN_THROWS();
	}
	/* NULL is a no-op in gpiod_line_info_free. */
	gpiod_line_info_free(phpgd_handle_ptr(info_zv));
	phpgd_released(info_zv);
}

ZEND_FUNCTION(gpiod_line_info_copy)
{
	zval *info_zv;
	struct gpiod_line_info *info, *result;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = gpiod_line_info_copy(info);
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_line_info);
}

ZEND_FUNCTION(gpiod_line_info_get_offset)
{
	zval *info_zv;
	struct gpiod_line_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_info_get_offset(info));
}

ZEND_FUNCTION(gpiod_line_info_get_name)
{
	zval *info_zv;
	struct gpiod_line_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpgd_return_string(return_value, gpiod_line_info_get_name(info));
}

ZEND_FUNCTION(gpiod_line_info_is_used)
{
	zval *info_zv;
	struct gpiod_line_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(gpiod_line_info_is_used(info));
}

ZEND_FUNCTION(gpiod_line_info_get_consumer)
{
	zval *info_zv;
	struct gpiod_line_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpgd_return_string(return_value, gpiod_line_info_get_consumer(info));
}

ZEND_FUNCTION(gpiod_line_info_get_direction)
{
	zval *info_zv;
	struct gpiod_line_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_info_get_direction(info));
}

ZEND_FUNCTION(gpiod_line_info_get_edge_detection)
{
	zval *info_zv;
	struct gpiod_line_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_info_get_edge_detection(info));
}

ZEND_FUNCTION(gpiod_line_info_get_bias)
{
	zval *info_zv;
	struct gpiod_line_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_info_get_bias(info));
}

ZEND_FUNCTION(gpiod_line_info_get_drive)
{
	zval *info_zv;
	struct gpiod_line_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_info_get_drive(info));
}

ZEND_FUNCTION(gpiod_line_info_is_active_low)
{
	zval *info_zv;
	struct gpiod_line_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(gpiod_line_info_is_active_low(info));
}

ZEND_FUNCTION(gpiod_line_info_is_debounced)
{
	zval *info_zv;
	struct gpiod_line_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(gpiod_line_info_is_debounced(info));
}

ZEND_FUNCTION(gpiod_line_info_get_debounce_period_us)
{
	zval *info_zv;
	struct gpiod_line_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_info_get_debounce_period_us(info));
}

ZEND_FUNCTION(gpiod_line_info_get_event_clock)
{
	zval *info_zv;
	struct gpiod_line_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_line_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_info_get_event_clock(info));
}

ZEND_FUNCTION(gpiod_info_event_free)
{
	zval *event_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(event_zv, phpgd_ce_gpiod_info_event)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in gpiod_info_event_free. */
	gpiod_info_event_free(phpgd_handle_ptr(event_zv));
	phpgd_released(event_zv);
}

ZEND_FUNCTION(gpiod_info_event_get_event_type)
{
	zval *event_zv;
	struct gpiod_info_event *event;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(event_zv, phpgd_ce_gpiod_info_event)
	ZEND_PARSE_PARAMETERS_END();

	event = phpgd_live(event_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_info_event_get_event_type(event));
}

ZEND_FUNCTION(gpiod_info_event_get_timestamp_ns)
{
	zval *event_zv;
	struct gpiod_info_event *event;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(event_zv, phpgd_ce_gpiod_info_event)
	ZEND_PARSE_PARAMETERS_END();

	event = phpgd_live(event_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	uint64_t timestamp_ns = gpiod_info_event_get_timestamp_ns(event);
#if SIZEOF_ZEND_LONG == 4
	/* A 32-bit zend_long holds 2.1 seconds of nanoseconds: a float there, as hrtime(true) returns. */
	RETURN_DOUBLE((double) timestamp_ns);
#else
	RETURN_LONG((zend_long) timestamp_ns);
#endif
}

ZEND_FUNCTION(gpiod_info_event_get_line_info)
{
	zval *event_zv;
	struct gpiod_info_event *event;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(event_zv, phpgd_ce_gpiod_info_event)
	ZEND_PARSE_PARAMETERS_END();

	event = phpgd_live(event_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	/* The info lies in the event and goes with it. */
	phpgd_box_borrowed(return_value, gpiod_info_event_get_line_info(event), phpgd_ce_gpiod_line_info, event);
}
