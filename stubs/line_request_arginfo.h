/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 16c47479eb7cedcf33bf30ae296e0c5713b1d812 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_release, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_get_chip_name, 0, 1, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_get_num_requested_lines, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_get_requested_offsets, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
	ZEND_ARG_TYPE_INFO(1, offsets, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, max_offsets, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_get_value, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_get_values_subset, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
	ZEND_ARG_TYPE_INFO(0, num_values, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, offsets, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, values, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_get_values, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
	ZEND_ARG_TYPE_INFO(1, values, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_set_value, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_set_values_subset, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
	ZEND_ARG_TYPE_INFO(0, num_values, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, offsets, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, values, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_set_values, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
	ZEND_ARG_TYPE_INFO(0, values, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_reconfigure_lines, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
	ZEND_ARG_OBJ_INFO(0, config, gpiod_line_config, 1)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_line_request_get_fd arginfo_gpiod_line_request_get_num_requested_lines

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_wait_edge_events, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
	ZEND_ARG_TYPE_MASK(0, timeout_ns, MAY_BE_LONG|MAY_BE_DOUBLE, NULL)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_line_request_read_edge_events, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, request, gpiod_line_request, 0)
	ZEND_ARG_OBJ_INFO(0, buffer, gpiod_edge_event_buffer, 1)
	ZEND_ARG_TYPE_INFO(0, max_events, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_gpiod_line_request___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_gpiod_line_request_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_gpiod_line_request_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(gpiod_line_request_release);
ZEND_FUNCTION(gpiod_line_request_get_chip_name);
ZEND_FUNCTION(gpiod_line_request_get_num_requested_lines);
ZEND_FUNCTION(gpiod_line_request_get_requested_offsets);
ZEND_FUNCTION(gpiod_line_request_get_value);
ZEND_FUNCTION(gpiod_line_request_get_values_subset);
ZEND_FUNCTION(gpiod_line_request_get_values);
ZEND_FUNCTION(gpiod_line_request_set_value);
ZEND_FUNCTION(gpiod_line_request_set_values_subset);
ZEND_FUNCTION(gpiod_line_request_set_values);
ZEND_FUNCTION(gpiod_line_request_reconfigure_lines);
ZEND_FUNCTION(gpiod_line_request_get_fd);
ZEND_FUNCTION(gpiod_line_request_wait_edge_events);
ZEND_FUNCTION(gpiod_line_request_read_edge_events);
ZEND_METHOD(gpiod_line_request, __construct);
ZEND_METHOD(gpiod_line_request, pointer);
ZEND_METHOD(gpiod_line_request, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(gpiod_line_request_release, arginfo_gpiod_line_request_release)
	ZEND_FE(gpiod_line_request_get_chip_name, arginfo_gpiod_line_request_get_chip_name)
	ZEND_FE(gpiod_line_request_get_num_requested_lines, arginfo_gpiod_line_request_get_num_requested_lines)
	ZEND_FE(gpiod_line_request_get_requested_offsets, arginfo_gpiod_line_request_get_requested_offsets)
	ZEND_FE(gpiod_line_request_get_value, arginfo_gpiod_line_request_get_value)
	ZEND_FE(gpiod_line_request_get_values_subset, arginfo_gpiod_line_request_get_values_subset)
	ZEND_FE(gpiod_line_request_get_values, arginfo_gpiod_line_request_get_values)
	ZEND_FE(gpiod_line_request_set_value, arginfo_gpiod_line_request_set_value)
	ZEND_FE(gpiod_line_request_set_values_subset, arginfo_gpiod_line_request_set_values_subset)
	ZEND_FE(gpiod_line_request_set_values, arginfo_gpiod_line_request_set_values)
	ZEND_FE(gpiod_line_request_reconfigure_lines, arginfo_gpiod_line_request_reconfigure_lines)
	ZEND_FE(gpiod_line_request_get_fd, arginfo_gpiod_line_request_get_fd)
	ZEND_FE(gpiod_line_request_wait_edge_events, arginfo_gpiod_line_request_wait_edge_events)
	ZEND_FE(gpiod_line_request_read_edge_events, arginfo_gpiod_line_request_read_edge_events)
	ZEND_FE_END
};

static const zend_function_entry class_gpiod_line_request_methods[] = {
	ZEND_ME(gpiod_line_request, __construct, arginfo_class_gpiod_line_request___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(gpiod_line_request, pointer, arginfo_class_gpiod_line_request_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(gpiod_line_request, fromPointer, arginfo_class_gpiod_line_request_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_gpiod_line_request(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "gpiod_line_request", class_gpiod_line_request_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
