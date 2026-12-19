#include "runtime.h"
#include "../stubs/chip_arginfo.h"

PHPGD_HANDLE_METHODS(gpiod_chip)
PHPGD_HANDLE_METHODS(gpiod_chip_info)

void phpgd_register_chip(void)
{
	phpgd_ce_gpiod_chip = register_class_gpiod_chip();
	phpgd_handle_setup(phpgd_ce_gpiod_chip);
	phpgd_ce_gpiod_chip_info = register_class_gpiod_chip_info();
	phpgd_handle_setup(phpgd_ce_gpiod_chip_info);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

ZEND_FUNCTION(gpiod_errno)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(PHPGD_G(last_errno));
}

ZEND_FUNCTION(gpiod_chip_open)
{
	char *path;
	size_t path_len;
	struct gpiod_chip *result;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STRING_OR_NULL(path, path_len)
	ZEND_PARSE_PARAMETERS_END();

	result = gpiod_chip_open(path);
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_chip);
}

ZEND_FUNCTION(gpiod_chip_close)
{
	zval *chip_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(chip_zv, phpgd_ce_gpiod_chip)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in gpiod_chip_close. */
	gpiod_chip_close(phpgd_handle_ptr(chip_zv));
	phpgd_released(chip_zv);
}

ZEND_FUNCTION(gpiod_chip_get_info)
{
	zval *chip_zv;
	struct gpiod_chip *chip;
	struct gpiod_chip_info *result;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(chip_zv, phpgd_ce_gpiod_chip)
	ZEND_PARSE_PARAMETERS_END();

	chip = phpgd_live(chip_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = gpiod_chip_get_info(chip);
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_chip_info);
}

ZEND_FUNCTION(gpiod_chip_get_path)
{
	zval *chip_zv;
	struct gpiod_chip *chip;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(chip_zv, phpgd_ce_gpiod_chip)
	ZEND_PARSE_PARAMETERS_END();

	chip = phpgd_live(chip_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpgd_return_string(return_value, gpiod_chip_get_path(chip));
}

ZEND_FUNCTION(gpiod_chip_get_line_info)
{
	zval *chip_zv;
	struct gpiod_chip *chip;
	zend_long offset_zl;
	unsigned int offset;
	struct gpiod_line_info *result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(chip_zv, phpgd_ce_gpiod_chip)
		Z_PARAM_LONG(offset_zl)
	ZEND_PARSE_PARAMETERS_END();

	chip = phpgd_live(chip_zv, 1);
	if (EG(exception) || !phpgd_u32(offset_zl, 2, &offset)) {
		RETURN_THROWS();
	}
	result = gpiod_chip_get_line_info(chip, offset);
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_line_info);
}

ZEND_FUNCTION(gpiod_chip_watch_line_info)
{
	zval *chip_zv;
	struct gpiod_chip *chip;
	zend_long offset_zl;
	unsigned int offset;
	struct gpiod_line_info *result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(chip_zv, phpgd_ce_gpiod_chip)
		Z_PARAM_LONG(offset_zl)
	ZEND_PARSE_PARAMETERS_END();

	chip = phpgd_live(chip_zv, 1);
	if (EG(exception) || !phpgd_u32(offset_zl, 2, &offset)) {
		RETURN_THROWS();
	}
	result = gpiod_chip_watch_line_info(chip, offset);
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_line_info);
}

ZEND_FUNCTION(gpiod_chip_unwatch_line_info)
{
	zval *chip_zv;
	struct gpiod_chip *chip;
	zend_long offset_zl;
	unsigned int offset;
	int result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(chip_zv, phpgd_ce_gpiod_chip)
		Z_PARAM_LONG(offset_zl)
	ZEND_PARSE_PARAMETERS_END();

	chip = phpgd_live(chip_zv, 1);
	if (EG(exception) || !phpgd_u32(offset_zl, 2, &offset)) {
		RETURN_THROWS();
	}
	result = gpiod_chip_unwatch_line_info(chip, offset);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_chip_get_fd)
{
	zval *chip_zv;
	struct gpiod_chip *chip;
	int result;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(chip_zv, phpgd_ce_gpiod_chip)
	ZEND_PARSE_PARAMETERS_END();

	chip = phpgd_live(chip_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = gpiod_chip_get_fd(chip);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_chip_wait_info_event)
{
	zval *chip_zv;
	struct gpiod_chip *chip;
	zval *timeout_zv;
	int64_t timeout_ns;
	int result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(chip_zv, phpgd_ce_gpiod_chip)
		Z_PARAM_NUMBER(timeout_zv)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpgd_timeout_ns(timeout_zv, 2, &timeout_ns)) {
		RETURN_THROWS();
	}
	chip = phpgd_live(chip_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = gpiod_chip_wait_info_event(chip, timeout_ns);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_chip_read_info_event)
{
	zval *chip_zv;
	struct gpiod_chip *chip;
	struct gpiod_info_event *result;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(chip_zv, phpgd_ce_gpiod_chip)
	ZEND_PARSE_PARAMETERS_END();

	chip = phpgd_live(chip_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = gpiod_chip_read_info_event(chip);
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_info_event);
}

ZEND_FUNCTION(gpiod_chip_get_line_offset_from_name)
{
	zval *chip_zv;
	struct gpiod_chip *chip;
	char *name;
	size_t name_len;
	int result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(chip_zv, phpgd_ce_gpiod_chip)
		Z_PARAM_STRING_OR_NULL(name, name_len)
	ZEND_PARSE_PARAMETERS_END();

	chip = phpgd_live(chip_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = gpiod_chip_get_line_offset_from_name(chip, name);
	PHPGD_FAILED(result < 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(gpiod_chip_request_lines)
{
	zval *chip_zv, *req_cfg_zv, *line_cfg_zv;
	struct gpiod_chip *chip;
	struct gpiod_request_config *req_cfg;
	struct gpiod_line_config *line_cfg;
	struct gpiod_line_request *result;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(chip_zv, phpgd_ce_gpiod_chip)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(req_cfg_zv, phpgd_ce_gpiod_request_config)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(line_cfg_zv, phpgd_ce_gpiod_line_config)
	ZEND_PARSE_PARAMETERS_END();

	chip = phpgd_live(chip_zv, 1);
	req_cfg = phpgd_optional(req_cfg_zv);
	line_cfg = phpgd_optional(line_cfg_zv);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = gpiod_chip_request_lines(chip, req_cfg, line_cfg);
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_line_request);
}

ZEND_FUNCTION(gpiod_chip_info_free)
{
	zval *info_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_chip_info)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in gpiod_chip_info_free. */
	gpiod_chip_info_free(phpgd_handle_ptr(info_zv));
	phpgd_released(info_zv);
}

ZEND_FUNCTION(gpiod_chip_info_get_name)
{
	zval *info_zv;
	struct gpiod_chip_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_chip_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpgd_return_string(return_value, gpiod_chip_info_get_name(info));
}

ZEND_FUNCTION(gpiod_chip_info_get_label)
{
	zval *info_zv;
	struct gpiod_chip_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_chip_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpgd_return_string(return_value, gpiod_chip_info_get_label(info));
}

ZEND_FUNCTION(gpiod_chip_info_get_num_lines)
{
	zval *info_zv;
	struct gpiod_chip_info *info;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(info_zv, phpgd_ce_gpiod_chip_info)
	ZEND_PARSE_PARAMETERS_END();

	info = phpgd_live(info_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_chip_info_get_num_lines(info));
}

ZEND_FUNCTION(gpiod_is_gpiochip_device)
{
	char *path;
	size_t path_len;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STRING_OR_NULL(path, path_len)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(gpiod_is_gpiochip_device(path));
}

ZEND_FUNCTION(gpiod_api_version)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpgd_return_string(return_value, gpiod_api_version());
}
