/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 45ce382a27abd150977215cfe6a5f8bdc879e4e3 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_line_settings_new, 0, 0, gpiod_line_settings, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_settings_free, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_line_settings_reset arginfo_gpiod_line_settings_free

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_line_settings_copy, 0, 1, gpiod_line_settings, 1)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_settings_set_direction, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 0)
	ZEND_ARG_TYPE_INFO(0, direction, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_settings_get_direction, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_settings_set_edge_detection, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 0)
	ZEND_ARG_TYPE_INFO(0, edge, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_line_settings_get_edge_detection arginfo_gpiod_line_settings_get_direction

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_settings_set_bias, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 0)
	ZEND_ARG_TYPE_INFO(0, bias, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_line_settings_get_bias arginfo_gpiod_line_settings_get_direction

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_settings_set_drive, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 0)
	ZEND_ARG_TYPE_INFO(0, drive, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_line_settings_get_drive arginfo_gpiod_line_settings_get_direction

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_settings_set_active_low, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 0)
	ZEND_ARG_TYPE_INFO(0, active_low, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_settings_get_active_low, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_settings_set_debounce_period_us, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 0)
	ZEND_ARG_TYPE_INFO(0, period, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_line_settings_get_debounce_period_us arginfo_gpiod_line_settings_get_direction

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_settings_set_event_clock, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 0)
	ZEND_ARG_TYPE_INFO(0, event_clock, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_line_settings_get_event_clock arginfo_gpiod_line_settings_get_direction

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_settings_set_output_value, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_line_settings_get_output_value arginfo_gpiod_line_settings_get_direction

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_gpiod_line_settings___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_gpiod_line_settings_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_gpiod_line_settings_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(gpiod_line_settings_new);
ZEND_FUNCTION(gpiod_line_settings_free);
ZEND_FUNCTION(gpiod_line_settings_reset);
ZEND_FUNCTION(gpiod_line_settings_copy);
ZEND_FUNCTION(gpiod_line_settings_set_direction);
ZEND_FUNCTION(gpiod_line_settings_get_direction);
ZEND_FUNCTION(gpiod_line_settings_set_edge_detection);
ZEND_FUNCTION(gpiod_line_settings_get_edge_detection);
ZEND_FUNCTION(gpiod_line_settings_set_bias);
ZEND_FUNCTION(gpiod_line_settings_get_bias);
ZEND_FUNCTION(gpiod_line_settings_set_drive);
ZEND_FUNCTION(gpiod_line_settings_get_drive);
ZEND_FUNCTION(gpiod_line_settings_set_active_low);
ZEND_FUNCTION(gpiod_line_settings_get_active_low);
ZEND_FUNCTION(gpiod_line_settings_set_debounce_period_us);
ZEND_FUNCTION(gpiod_line_settings_get_debounce_period_us);
ZEND_FUNCTION(gpiod_line_settings_set_event_clock);
ZEND_FUNCTION(gpiod_line_settings_get_event_clock);
ZEND_FUNCTION(gpiod_line_settings_set_output_value);
ZEND_FUNCTION(gpiod_line_settings_get_output_value);
ZEND_METHOD(gpiod_line_settings, __construct);
ZEND_METHOD(gpiod_line_settings, pointer);
ZEND_METHOD(gpiod_line_settings, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(gpiod_line_settings_new, arginfo_gpiod_line_settings_new)
	ZEND_FE(gpiod_line_settings_free, arginfo_gpiod_line_settings_free)
	ZEND_FE(gpiod_line_settings_reset, arginfo_gpiod_line_settings_reset)
	ZEND_FE(gpiod_line_settings_copy, arginfo_gpiod_line_settings_copy)
	ZEND_FE(gpiod_line_settings_set_direction, arginfo_gpiod_line_settings_set_direction)
	ZEND_FE(gpiod_line_settings_get_direction, arginfo_gpiod_line_settings_get_direction)
	ZEND_FE(gpiod_line_settings_set_edge_detection, arginfo_gpiod_line_settings_set_edge_detection)
	ZEND_FE(gpiod_line_settings_get_edge_detection, arginfo_gpiod_line_settings_get_edge_detection)
	ZEND_FE(gpiod_line_settings_set_bias, arginfo_gpiod_line_settings_set_bias)
	ZEND_FE(gpiod_line_settings_get_bias, arginfo_gpiod_line_settings_get_bias)
	ZEND_FE(gpiod_line_settings_set_drive, arginfo_gpiod_line_settings_set_drive)
	ZEND_FE(gpiod_line_settings_get_drive, arginfo_gpiod_line_settings_get_drive)
	ZEND_FE(gpiod_line_settings_set_active_low, arginfo_gpiod_line_settings_set_active_low)
	ZEND_FE(gpiod_line_settings_get_active_low, arginfo_gpiod_line_settings_get_active_low)
	ZEND_FE(gpiod_line_settings_set_debounce_period_us, arginfo_gpiod_line_settings_set_debounce_period_us)
	ZEND_FE(gpiod_line_settings_get_debounce_period_us, arginfo_gpiod_line_settings_get_debounce_period_us)
	ZEND_FE(gpiod_line_settings_set_event_clock, arginfo_gpiod_line_settings_set_event_clock)
	ZEND_FE(gpiod_line_settings_get_event_clock, arginfo_gpiod_line_settings_get_event_clock)
	ZEND_FE(gpiod_line_settings_set_output_value, arginfo_gpiod_line_settings_set_output_value)
	ZEND_FE(gpiod_line_settings_get_output_value, arginfo_gpiod_line_settings_get_output_value)
	ZEND_FE_END
};

static const zend_function_entry class_gpiod_line_settings_methods[] = {
	ZEND_ME(gpiod_line_settings, __construct, arginfo_class_gpiod_line_settings___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(gpiod_line_settings, pointer, arginfo_class_gpiod_line_settings_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(gpiod_line_settings, fromPointer, arginfo_class_gpiod_line_settings_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static void register_line_settings_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("GPIOD_LINE_VALUE_ERROR", GPIOD_LINE_VALUE_ERROR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_VALUE_INACTIVE", GPIOD_LINE_VALUE_INACTIVE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_VALUE_ACTIVE", GPIOD_LINE_VALUE_ACTIVE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_DIRECTION_AS_IS", GPIOD_LINE_DIRECTION_AS_IS, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_DIRECTION_INPUT", GPIOD_LINE_DIRECTION_INPUT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_DIRECTION_OUTPUT", GPIOD_LINE_DIRECTION_OUTPUT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_EDGE_NONE", GPIOD_LINE_EDGE_NONE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_EDGE_RISING", GPIOD_LINE_EDGE_RISING, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_EDGE_FALLING", GPIOD_LINE_EDGE_FALLING, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_EDGE_BOTH", GPIOD_LINE_EDGE_BOTH, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_BIAS_AS_IS", GPIOD_LINE_BIAS_AS_IS, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_BIAS_UNKNOWN", GPIOD_LINE_BIAS_UNKNOWN, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_BIAS_DISABLED", GPIOD_LINE_BIAS_DISABLED, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_BIAS_PULL_UP", GPIOD_LINE_BIAS_PULL_UP, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_BIAS_PULL_DOWN", GPIOD_LINE_BIAS_PULL_DOWN, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_DRIVE_PUSH_PULL", GPIOD_LINE_DRIVE_PUSH_PULL, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_DRIVE_OPEN_DRAIN", GPIOD_LINE_DRIVE_OPEN_DRAIN, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_DRIVE_OPEN_SOURCE", GPIOD_LINE_DRIVE_OPEN_SOURCE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_CLOCK_MONOTONIC", GPIOD_LINE_CLOCK_MONOTONIC, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_CLOCK_REALTIME", GPIOD_LINE_CLOCK_REALTIME, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_LINE_CLOCK_HTE", GPIOD_LINE_CLOCK_HTE, CONST_PERSISTENT);
}

static zend_class_entry *register_class_gpiod_line_settings(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "gpiod_line_settings", class_gpiod_line_settings_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
