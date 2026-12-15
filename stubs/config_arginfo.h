/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 64bea526e887f840ca1f55cf7804e2c3062d78b5 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_line_config_new, 0, 0, gpiod_line_config, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_config_free, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, config, gpiod_line_config, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_line_config_reset arginfo_gpiod_line_config_free

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_config_add_line_settings, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, config, gpiod_line_config, 0)
	ZEND_ARG_TYPE_INFO(0, offsets, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, num_offsets, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, settings, gpiod_line_settings, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_line_config_get_line_settings, 0, 2, gpiod_line_settings, 1)
	ZEND_ARG_OBJ_INFO(0, config, gpiod_line_config, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_config_set_output_values, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, config, gpiod_line_config, 0)
	ZEND_ARG_TYPE_INFO(0, values, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, num_values, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_config_get_num_configured_offsets, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, config, gpiod_line_config, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_config_get_configured_offsets, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, config, gpiod_line_config, 0)
	ZEND_ARG_TYPE_INFO(1, offsets, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, max_offsets, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_request_config_new, 0, 0, gpiod_request_config, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_request_config_free, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, config, gpiod_request_config, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_request_config_set_consumer, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, config, gpiod_request_config, 0)
	ZEND_ARG_TYPE_INFO(0, consumer, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_request_config_get_consumer, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, config, gpiod_request_config, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_request_config_set_event_buffer_size, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, config, gpiod_request_config, 0)
	ZEND_ARG_TYPE_INFO(0, event_buffer_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_request_config_get_event_buffer_size, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, config, gpiod_request_config, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_gpiod_line_config___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_gpiod_line_config_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_gpiod_line_config_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_gpiod_request_config___construct arginfo_class_gpiod_line_config___construct

#define arginfo_class_gpiod_request_config_pointer arginfo_class_gpiod_line_config_pointer

#define arginfo_class_gpiod_request_config_fromPointer arginfo_class_gpiod_line_config_fromPointer

ZEND_FUNCTION(gpiod_line_config_new);
ZEND_FUNCTION(gpiod_line_config_free);
ZEND_FUNCTION(gpiod_line_config_reset);
ZEND_FUNCTION(gpiod_line_config_add_line_settings);
ZEND_FUNCTION(gpiod_line_config_get_line_settings);
ZEND_FUNCTION(gpiod_line_config_set_output_values);
ZEND_FUNCTION(gpiod_line_config_get_num_configured_offsets);
ZEND_FUNCTION(gpiod_line_config_get_configured_offsets);
ZEND_FUNCTION(gpiod_request_config_new);
ZEND_FUNCTION(gpiod_request_config_free);
ZEND_FUNCTION(gpiod_request_config_set_consumer);
ZEND_FUNCTION(gpiod_request_config_get_consumer);
ZEND_FUNCTION(gpiod_request_config_set_event_buffer_size);
ZEND_FUNCTION(gpiod_request_config_get_event_buffer_size);
ZEND_METHOD(gpiod_line_config, __construct);
ZEND_METHOD(gpiod_line_config, pointer);
ZEND_METHOD(gpiod_line_config, fromPointer);
ZEND_METHOD(gpiod_request_config, __construct);
ZEND_METHOD(gpiod_request_config, pointer);
ZEND_METHOD(gpiod_request_config, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(gpiod_line_config_new, arginfo_gpiod_line_config_new)
	ZEND_FE(gpiod_line_config_free, arginfo_gpiod_line_config_free)
	ZEND_FE(gpiod_line_config_reset, arginfo_gpiod_line_config_reset)
	ZEND_FE(gpiod_line_config_add_line_settings, arginfo_gpiod_line_config_add_line_settings)
	ZEND_FE(gpiod_line_config_get_line_settings, arginfo_gpiod_line_config_get_line_settings)
	ZEND_FE(gpiod_line_config_set_output_values, arginfo_gpiod_line_config_set_output_values)
	ZEND_FE(gpiod_line_config_get_num_configured_offsets, arginfo_gpiod_line_config_get_num_configured_offsets)
	ZEND_FE(gpiod_line_config_get_configured_offsets, arginfo_gpiod_line_config_get_configured_offsets)
	ZEND_FE(gpiod_request_config_new, arginfo_gpiod_request_config_new)
	ZEND_FE(gpiod_request_config_free, arginfo_gpiod_request_config_free)
	ZEND_FE(gpiod_request_config_set_consumer, arginfo_gpiod_request_config_set_consumer)
	ZEND_FE(gpiod_request_config_get_consumer, arginfo_gpiod_request_config_get_consumer)
	ZEND_FE(gpiod_request_config_set_event_buffer_size, arginfo_gpiod_request_config_set_event_buffer_size)
	ZEND_FE(gpiod_request_config_get_event_buffer_size, arginfo_gpiod_request_config_get_event_buffer_size)
	ZEND_FE_END
};

static const zend_function_entry class_gpiod_line_config_methods[] = {
	ZEND_ME(gpiod_line_config, __construct, arginfo_class_gpiod_line_config___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(gpiod_line_config, pointer, arginfo_class_gpiod_line_config_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(gpiod_line_config, fromPointer, arginfo_class_gpiod_line_config_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_gpiod_request_config_methods[] = {
	ZEND_ME(gpiod_request_config, __construct, arginfo_class_gpiod_request_config___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(gpiod_request_config, pointer, arginfo_class_gpiod_request_config_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(gpiod_request_config, fromPointer, arginfo_class_gpiod_request_config_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_gpiod_line_config(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "gpiod_line_config", class_gpiod_line_config_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_gpiod_request_config(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "gpiod_request_config", class_gpiod_request_config_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
