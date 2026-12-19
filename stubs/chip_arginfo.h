/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: dd8956c5fe7095ebbbad0226c18c0763a49c91a6 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_errno, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_chip_open, 0, 1, gpiod_chip, 1)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_chip_close, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, chip, gpiod_chip, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_chip_get_info, 0, 1, gpiod_chip_info, 1)
	ZEND_ARG_OBJ_INFO(0, chip, gpiod_chip, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_chip_get_path, 0, 1, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, chip, gpiod_chip, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_chip_get_line_info, 0, 2, gpiod_line_info, 1)
	ZEND_ARG_OBJ_INFO(0, chip, gpiod_chip, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_chip_watch_line_info arginfo_gpiod_chip_get_line_info

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_chip_unwatch_line_info, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, chip, gpiod_chip, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_chip_get_fd, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, chip, gpiod_chip, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_chip_wait_info_event, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, chip, gpiod_chip, 0)
	ZEND_ARG_TYPE_MASK(0, timeout_ns, MAY_BE_LONG|MAY_BE_DOUBLE, NULL)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_chip_read_info_event, 0, 1, gpiod_info_event, 1)
	ZEND_ARG_OBJ_INFO(0, chip, gpiod_chip, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_chip_get_line_offset_from_name, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, chip, gpiod_chip, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gpiod_chip_request_lines, 0, 3, gpiod_line_request, 1)
	ZEND_ARG_OBJ_INFO(0, chip, gpiod_chip, 0)
	ZEND_ARG_OBJ_INFO(0, req_cfg, gpiod_request_config, 1)
	ZEND_ARG_OBJ_INFO(0, line_cfg, gpiod_line_config, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_chip_info_free, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, info, gpiod_chip_info, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_chip_info_get_name, 0, 1, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, info, gpiod_chip_info, 0)
ZEND_END_ARG_INFO()

#define arginfo_gpiod_chip_info_get_label arginfo_gpiod_chip_info_get_name

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_chip_info_get_num_lines, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, info, gpiod_chip_info, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_is_gpiochip_device, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gpiod_api_version, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_gpiod_chip___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_gpiod_chip_pointer arginfo_gpiod_errno

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_gpiod_chip_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_gpiod_chip_info___construct arginfo_class_gpiod_chip___construct

#define arginfo_class_gpiod_chip_info_pointer arginfo_gpiod_errno

#define arginfo_class_gpiod_chip_info_fromPointer arginfo_class_gpiod_chip_fromPointer

ZEND_FUNCTION(gpiod_errno);
ZEND_FUNCTION(gpiod_chip_open);
ZEND_FUNCTION(gpiod_chip_close);
ZEND_FUNCTION(gpiod_chip_get_info);
ZEND_FUNCTION(gpiod_chip_get_path);
ZEND_FUNCTION(gpiod_chip_get_line_info);
ZEND_FUNCTION(gpiod_chip_watch_line_info);
ZEND_FUNCTION(gpiod_chip_unwatch_line_info);
ZEND_FUNCTION(gpiod_chip_get_fd);
ZEND_FUNCTION(gpiod_chip_wait_info_event);
ZEND_FUNCTION(gpiod_chip_read_info_event);
ZEND_FUNCTION(gpiod_chip_get_line_offset_from_name);
ZEND_FUNCTION(gpiod_chip_request_lines);
ZEND_FUNCTION(gpiod_chip_info_free);
ZEND_FUNCTION(gpiod_chip_info_get_name);
ZEND_FUNCTION(gpiod_chip_info_get_label);
ZEND_FUNCTION(gpiod_chip_info_get_num_lines);
ZEND_FUNCTION(gpiod_is_gpiochip_device);
ZEND_FUNCTION(gpiod_api_version);
ZEND_METHOD(gpiod_chip, __construct);
ZEND_METHOD(gpiod_chip, pointer);
ZEND_METHOD(gpiod_chip, fromPointer);
ZEND_METHOD(gpiod_chip_info, __construct);
ZEND_METHOD(gpiod_chip_info, pointer);
ZEND_METHOD(gpiod_chip_info, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(gpiod_errno, arginfo_gpiod_errno)
	ZEND_FE(gpiod_chip_open, arginfo_gpiod_chip_open)
	ZEND_FE(gpiod_chip_close, arginfo_gpiod_chip_close)
	ZEND_FE(gpiod_chip_get_info, arginfo_gpiod_chip_get_info)
	ZEND_FE(gpiod_chip_get_path, arginfo_gpiod_chip_get_path)
	ZEND_FE(gpiod_chip_get_line_info, arginfo_gpiod_chip_get_line_info)
	ZEND_FE(gpiod_chip_watch_line_info, arginfo_gpiod_chip_watch_line_info)
	ZEND_FE(gpiod_chip_unwatch_line_info, arginfo_gpiod_chip_unwatch_line_info)
	ZEND_FE(gpiod_chip_get_fd, arginfo_gpiod_chip_get_fd)
	ZEND_FE(gpiod_chip_wait_info_event, arginfo_gpiod_chip_wait_info_event)
	ZEND_FE(gpiod_chip_read_info_event, arginfo_gpiod_chip_read_info_event)
	ZEND_FE(gpiod_chip_get_line_offset_from_name, arginfo_gpiod_chip_get_line_offset_from_name)
	ZEND_FE(gpiod_chip_request_lines, arginfo_gpiod_chip_request_lines)
	ZEND_FE(gpiod_chip_info_free, arginfo_gpiod_chip_info_free)
	ZEND_FE(gpiod_chip_info_get_name, arginfo_gpiod_chip_info_get_name)
	ZEND_FE(gpiod_chip_info_get_label, arginfo_gpiod_chip_info_get_label)
	ZEND_FE(gpiod_chip_info_get_num_lines, arginfo_gpiod_chip_info_get_num_lines)
	ZEND_FE(gpiod_is_gpiochip_device, arginfo_gpiod_is_gpiochip_device)
	ZEND_FE(gpiod_api_version, arginfo_gpiod_api_version)
	ZEND_FE_END
};

static const zend_function_entry class_gpiod_chip_methods[] = {
	ZEND_ME(gpiod_chip, __construct, arginfo_class_gpiod_chip___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(gpiod_chip, pointer, arginfo_class_gpiod_chip_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(gpiod_chip, fromPointer, arginfo_class_gpiod_chip_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_gpiod_chip_info_methods[] = {
	ZEND_ME(gpiod_chip_info, __construct, arginfo_class_gpiod_chip_info___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(gpiod_chip_info, pointer, arginfo_class_gpiod_chip_info_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(gpiod_chip_info, fromPointer, arginfo_class_gpiod_chip_info_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_gpiod_chip(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "gpiod_chip", class_gpiod_chip_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_gpiod_chip_info(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "gpiod_chip_info", class_gpiod_chip_info_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
