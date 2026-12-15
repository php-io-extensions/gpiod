/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 111449438dd1c52b250461eed757e9e2175307ef */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_info_free, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, info, gpiod_line_info, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_line_info_copy, 0, 1, gpiod_line_info, 1)
	ZEND_ARG_OBJ_INFO(0, info, gpiod_line_info, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_info_get_offset, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, info, gpiod_line_info, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_info_get_name, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, info, gpiod_line_info, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_info_is_used, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, info, gpiod_line_info, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_line_info_get_consumer arginfo_gpiod_line_info_get_name

#define arginfo_gpiod_line_info_get_direction arginfo_gpiod_line_info_get_offset

#define arginfo_gpiod_line_info_get_edge_detection arginfo_gpiod_line_info_get_offset

#define arginfo_gpiod_line_info_get_bias arginfo_gpiod_line_info_get_offset

#define arginfo_gpiod_line_info_get_drive arginfo_gpiod_line_info_get_offset

#define arginfo_gpiod_line_info_is_active_low arginfo_gpiod_line_info_is_used

#define arginfo_gpiod_line_info_is_debounced arginfo_gpiod_line_info_is_used

#define arginfo_gpiod_line_info_get_debounce_period_us arginfo_gpiod_line_info_get_offset

#define arginfo_gpiod_line_info_get_event_clock arginfo_gpiod_line_info_get_offset

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_info_event_free, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, event, gpiod_info_event, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_info_event_get_event_type, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, event, gpiod_info_event, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_gpiod_info_event_get_timestamp_ns, 0, 1, MAY_BE_LONG|MAY_BE_DOUBLE)
	ZEND_ARG_OBJ_INFO(0, event, gpiod_info_event, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_info_event_get_line_info, 0, 1, gpiod_line_info, 0)
	ZEND_ARG_OBJ_INFO(0, event, gpiod_info_event, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_gpiod_line_info___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_gpiod_line_info_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_gpiod_line_info_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_gpiod_info_event___construct arginfo_class_gpiod_line_info___construct

#define arginfo_class_gpiod_info_event_pointer arginfo_class_gpiod_line_info_pointer

#define arginfo_class_gpiod_info_event_fromPointer arginfo_class_gpiod_line_info_fromPointer

ZEND_FUNCTION(gpiod_line_info_free);
ZEND_FUNCTION(gpiod_line_info_copy);
ZEND_FUNCTION(gpiod_line_info_get_offset);
ZEND_FUNCTION(gpiod_line_info_get_name);
ZEND_FUNCTION(gpiod_line_info_is_used);
ZEND_FUNCTION(gpiod_line_info_get_consumer);
ZEND_FUNCTION(gpiod_line_info_get_direction);
ZEND_FUNCTION(gpiod_line_info_get_edge_detection);
ZEND_FUNCTION(gpiod_line_info_get_bias);
ZEND_FUNCTION(gpiod_line_info_get_drive);
ZEND_FUNCTION(gpiod_line_info_is_active_low);
ZEND_FUNCTION(gpiod_line_info_is_debounced);
ZEND_FUNCTION(gpiod_line_info_get_debounce_period_us);
ZEND_FUNCTION(gpiod_line_info_get_event_clock);
ZEND_FUNCTION(gpiod_info_event_free);
ZEND_FUNCTION(gpiod_info_event_get_event_type);
ZEND_FUNCTION(gpiod_info_event_get_timestamp_ns);
ZEND_FUNCTION(gpiod_info_event_get_line_info);
ZEND_METHOD(gpiod_line_info, __construct);
ZEND_METHOD(gpiod_line_info, pointer);
ZEND_METHOD(gpiod_line_info, fromPointer);
ZEND_METHOD(gpiod_info_event, __construct);
ZEND_METHOD(gpiod_info_event, pointer);
ZEND_METHOD(gpiod_info_event, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(gpiod_line_info_free, arginfo_gpiod_line_info_free)
	ZEND_FE(gpiod_line_info_copy, arginfo_gpiod_line_info_copy)
	ZEND_FE(gpiod_line_info_get_offset, arginfo_gpiod_line_info_get_offset)
	ZEND_FE(gpiod_line_info_get_name, arginfo_gpiod_line_info_get_name)
	ZEND_FE(gpiod_line_info_is_used, arginfo_gpiod_line_info_is_used)
	ZEND_FE(gpiod_line_info_get_consumer, arginfo_gpiod_line_info_get_consumer)
	ZEND_FE(gpiod_line_info_get_direction, arginfo_gpiod_line_info_get_direction)
	ZEND_FE(gpiod_line_info_get_edge_detection, arginfo_gpiod_line_info_get_edge_detection)
	ZEND_FE(gpiod_line_info_get_bias, arginfo_gpiod_line_info_get_bias)
	ZEND_FE(gpiod_line_info_get_drive, arginfo_gpiod_line_info_get_drive)
	ZEND_FE(gpiod_line_info_is_active_low, arginfo_gpiod_line_info_is_active_low)
	ZEND_FE(gpiod_line_info_is_debounced, arginfo_gpiod_line_info_is_debounced)
	ZEND_FE(gpiod_line_info_get_debounce_period_us, arginfo_gpiod_line_info_get_debounce_period_us)
	ZEND_FE(gpiod_line_info_get_event_clock, arginfo_gpiod_line_info_get_event_clock)
	ZEND_FE(gpiod_info_event_free, arginfo_gpiod_info_event_free)
	ZEND_FE(gpiod_info_event_get_event_type, arginfo_gpiod_info_event_get_event_type)
	ZEND_FE(gpiod_info_event_get_timestamp_ns, arginfo_gpiod_info_event_get_timestamp_ns)
	ZEND_FE(gpiod_info_event_get_line_info, arginfo_gpiod_info_event_get_line_info)
	ZEND_FE_END
};

static const zend_function_entry class_gpiod_line_info_methods[] = {
	ZEND_ME(gpiod_line_info, __construct, arginfo_class_gpiod_line_info___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(gpiod_line_info, pointer, arginfo_class_gpiod_line_info_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(gpiod_line_info, fromPointer, arginfo_class_gpiod_line_info_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_gpiod_info_event_methods[] = {
	ZEND_ME(gpiod_info_event, __construct, arginfo_class_gpiod_info_event___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(gpiod_info_event, pointer, arginfo_class_gpiod_info_event_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(gpiod_info_event, fromPointer, arginfo_class_gpiod_info_event_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static void register_line_info_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("GPIOD_INFO_EVENT_LINE_REQUESTED", GPIOD_INFO_EVENT_LINE_REQUESTED, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_INFO_EVENT_LINE_RELEASED", GPIOD_INFO_EVENT_LINE_RELEASED, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_INFO_EVENT_LINE_CONFIG_CHANGED", GPIOD_INFO_EVENT_LINE_CONFIG_CHANGED, CONST_PERSISTENT);
}

static zend_class_entry *register_class_gpiod_line_info(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "gpiod_line_info", class_gpiod_line_info_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_gpiod_info_event(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "gpiod_info_event", class_gpiod_info_event_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
