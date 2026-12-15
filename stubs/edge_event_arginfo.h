/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 0220af6dd1dc7cbf85fb39e75622349f598aa3d3 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_edge_event_free, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, event, gpiod_edge_event, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_edge_event_copy, 0, 1, gpiod_edge_event, 1)
	ZEND_ARG_OBJ_INFO(0, event, gpiod_edge_event, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_edge_event_get_event_type, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, event, gpiod_edge_event, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_gpiod_edge_event_get_timestamp_ns, 0, 1, MAY_BE_LONG|MAY_BE_DOUBLE)
	ZEND_ARG_OBJ_INFO(0, event, gpiod_edge_event, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_edge_event_get_line_offset arginfo_gpiod_edge_event_get_event_type

#define arginfo_gpiod_edge_event_get_global_seqno arginfo_gpiod_edge_event_get_event_type

#define arginfo_gpiod_edge_event_get_line_seqno arginfo_gpiod_edge_event_get_event_type

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_edge_event_buffer_new, 0, 1, gpiod_edge_event_buffer, 1)
	ZEND_ARG_TYPE_INFO(0, capacity, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_edge_event_buffer_get_capacity, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, buffer, gpiod_edge_event_buffer, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_edge_event_buffer_free, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, buffer, gpiod_edge_event_buffer, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_edge_event_buffer_get_event, 0, 2, gpiod_edge_event, 1)
	ZEND_ARG_OBJ_INFO(0, buffer, gpiod_edge_event_buffer, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_edge_event_buffer_get_num_events arginfo_gpiod_edge_event_buffer_get_capacity

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_gpiod_edge_event___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_gpiod_edge_event_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_gpiod_edge_event_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_gpiod_edge_event_buffer___construct arginfo_class_gpiod_edge_event___construct

#define arginfo_class_gpiod_edge_event_buffer_pointer arginfo_class_gpiod_edge_event_pointer

#define arginfo_class_gpiod_edge_event_buffer_fromPointer arginfo_class_gpiod_edge_event_fromPointer

ZEND_FUNCTION(gpiod_edge_event_free);
ZEND_FUNCTION(gpiod_edge_event_copy);
ZEND_FUNCTION(gpiod_edge_event_get_event_type);
ZEND_FUNCTION(gpiod_edge_event_get_timestamp_ns);
ZEND_FUNCTION(gpiod_edge_event_get_line_offset);
ZEND_FUNCTION(gpiod_edge_event_get_global_seqno);
ZEND_FUNCTION(gpiod_edge_event_get_line_seqno);
ZEND_FUNCTION(gpiod_edge_event_buffer_new);
ZEND_FUNCTION(gpiod_edge_event_buffer_get_capacity);
ZEND_FUNCTION(gpiod_edge_event_buffer_free);
ZEND_FUNCTION(gpiod_edge_event_buffer_get_event);
ZEND_FUNCTION(gpiod_edge_event_buffer_get_num_events);
ZEND_METHOD(gpiod_edge_event, __construct);
ZEND_METHOD(gpiod_edge_event, pointer);
ZEND_METHOD(gpiod_edge_event, fromPointer);
ZEND_METHOD(gpiod_edge_event_buffer, __construct);
ZEND_METHOD(gpiod_edge_event_buffer, pointer);
ZEND_METHOD(gpiod_edge_event_buffer, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(gpiod_edge_event_free, arginfo_gpiod_edge_event_free)
	ZEND_FE(gpiod_edge_event_copy, arginfo_gpiod_edge_event_copy)
	ZEND_FE(gpiod_edge_event_get_event_type, arginfo_gpiod_edge_event_get_event_type)
	ZEND_FE(gpiod_edge_event_get_timestamp_ns, arginfo_gpiod_edge_event_get_timestamp_ns)
	ZEND_FE(gpiod_edge_event_get_line_offset, arginfo_gpiod_edge_event_get_line_offset)
	ZEND_FE(gpiod_edge_event_get_global_seqno, arginfo_gpiod_edge_event_get_global_seqno)
	ZEND_FE(gpiod_edge_event_get_line_seqno, arginfo_gpiod_edge_event_get_line_seqno)
	ZEND_FE(gpiod_edge_event_buffer_new, arginfo_gpiod_edge_event_buffer_new)
	ZEND_FE(gpiod_edge_event_buffer_get_capacity, arginfo_gpiod_edge_event_buffer_get_capacity)
	ZEND_FE(gpiod_edge_event_buffer_free, arginfo_gpiod_edge_event_buffer_free)
	ZEND_FE(gpiod_edge_event_buffer_get_event, arginfo_gpiod_edge_event_buffer_get_event)
	ZEND_FE(gpiod_edge_event_buffer_get_num_events, arginfo_gpiod_edge_event_buffer_get_num_events)
	ZEND_FE_END
};

static const zend_function_entry class_gpiod_edge_event_methods[] = {
	ZEND_ME(gpiod_edge_event, __construct, arginfo_class_gpiod_edge_event___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(gpiod_edge_event, pointer, arginfo_class_gpiod_edge_event_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(gpiod_edge_event, fromPointer, arginfo_class_gpiod_edge_event_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_gpiod_edge_event_buffer_methods[] = {
	ZEND_ME(gpiod_edge_event_buffer, __construct, arginfo_class_gpiod_edge_event_buffer___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(gpiod_edge_event_buffer, pointer, arginfo_class_gpiod_edge_event_buffer_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(gpiod_edge_event_buffer, fromPointer, arginfo_class_gpiod_edge_event_buffer_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static void register_edge_event_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("GPIOD_EDGE_EVENT_RISING_EDGE", GPIOD_EDGE_EVENT_RISING_EDGE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GPIOD_EDGE_EVENT_FALLING_EDGE", GPIOD_EDGE_EVENT_FALLING_EDGE, CONST_PERSISTENT);
}

static zend_class_entry *register_class_gpiod_edge_event(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "gpiod_edge_event", class_gpiod_edge_event_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_gpiod_edge_event_buffer(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "gpiod_edge_event_buffer", class_gpiod_edge_event_buffer_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
