#include "runtime.h"
#include "../stubs/line_settings_arginfo.h"

PHPGD_HANDLE_METHODS(gpiod_line_settings)

void phpgd_register_line_settings(int module_number)
{
	register_line_settings_symbols(module_number);
	phpgd_ce_gpiod_line_settings = register_class_gpiod_line_settings();
	phpgd_handle_setup(phpgd_ce_gpiod_line_settings);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

ZEND_FUNCTION(gpiod_line_settings_new)
{
	ZEND_PARSE_PARAMETERS_NONE();

	struct gpiod_line_settings *result;
	result = gpiod_line_settings_new();
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_line_settings);
}

ZEND_FUNCTION(gpiod_line_settings_free)
{
	zval *settings_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in gpiod_line_settings_free. */
	gpiod_line_settings_free(phpgd_handle_ptr(settings_zv));
	phpgd_released(settings_zv);
}

ZEND_FUNCTION(gpiod_line_settings_reset)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	gpiod_line_settings_reset(settings);
}

ZEND_FUNCTION(gpiod_line_settings_copy)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings, *result;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = gpiod_line_settings_copy(settings);
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_line_settings);
}

ZEND_FUNCTION(gpiod_line_settings_set_direction)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;
	zend_long direction_zl;
	int direction, result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
		Z_PARAM_LONG(direction_zl)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception) || !phpgd_i32(direction_zl, 2, &direction)) {
		RETURN_THROWS();
	}
	result = gpiod_line_settings_set_direction(settings, (enum gpiod_line_direction) direction);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_settings_get_direction)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_settings_get_direction(settings));
}

ZEND_FUNCTION(gpiod_line_settings_set_edge_detection)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;
	zend_long edge_zl;
	int edge, result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
		Z_PARAM_LONG(edge_zl)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception) || !phpgd_i32(edge_zl, 2, &edge)) {
		RETURN_THROWS();
	}
	result = gpiod_line_settings_set_edge_detection(settings, (enum gpiod_line_edge) edge);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_settings_get_edge_detection)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_settings_get_edge_detection(settings));
}

ZEND_FUNCTION(gpiod_line_settings_set_bias)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;
	zend_long bias_zl;
	int bias, result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
		Z_PARAM_LONG(bias_zl)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception) || !phpgd_i32(bias_zl, 2, &bias)) {
		RETURN_THROWS();
	}
	result = gpiod_line_settings_set_bias(settings, (enum gpiod_line_bias) bias);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_settings_get_bias)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_settings_get_bias(settings));
}

ZEND_FUNCTION(gpiod_line_settings_set_drive)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;
	zend_long drive_zl;
	int drive, result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
		Z_PARAM_LONG(drive_zl)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception) || !phpgd_i32(drive_zl, 2, &drive)) {
		RETURN_THROWS();
	}
	result = gpiod_line_settings_set_drive(settings, (enum gpiod_line_drive) drive);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_settings_get_drive)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_settings_get_drive(settings));
}

ZEND_FUNCTION(gpiod_line_settings_set_active_low)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;
	bool active_low;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
		Z_PARAM_BOOL(active_low)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	gpiod_line_settings_set_active_low(settings, active_low);
}

ZEND_FUNCTION(gpiod_line_settings_get_active_low)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_BOOL(gpiod_line_settings_get_active_low(settings));
}

ZEND_FUNCTION(gpiod_line_settings_set_debounce_period_us)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;
	zend_long period_zl;
	size_t period;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
		Z_PARAM_LONG(period_zl)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception) || !phpgd_size(period_zl, 2, &period)) {
		RETURN_THROWS();
	}
	gpiod_line_settings_set_debounce_period_us(settings, period);
}

ZEND_FUNCTION(gpiod_line_settings_get_debounce_period_us)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_settings_get_debounce_period_us(settings));
}

ZEND_FUNCTION(gpiod_line_settings_set_event_clock)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;
	zend_long event_clock_zl;
	int event_clock, result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
		Z_PARAM_LONG(event_clock_zl)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception) || !phpgd_i32(event_clock_zl, 2, &event_clock)) {
		RETURN_THROWS();
	}
	result = gpiod_line_settings_set_event_clock(settings, (enum gpiod_line_clock) event_clock);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_settings_get_event_clock)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_settings_get_event_clock(settings));
}

ZEND_FUNCTION(gpiod_line_settings_set_output_value)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;
	zend_long value_zl;
	int value, result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
		Z_PARAM_LONG(value_zl)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception) || !phpgd_i32(value_zl, 2, &value)) {
		RETURN_THROWS();
	}
	result = gpiod_line_settings_set_output_value(settings, (enum gpiod_line_value) value);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_line_settings_get_output_value)
{
	zval *settings_zv;
	struct gpiod_line_settings *settings;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(settings_zv, phpgd_ce_gpiod_line_settings)
	ZEND_PARSE_PARAMETERS_END();

	settings = phpgd_live(settings_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_line_settings_get_output_value(settings));
}
