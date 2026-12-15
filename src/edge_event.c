#include "runtime.h"
#include "../stubs/edge_event_arginfo.h"

PHPGD_HANDLE_METHODS(gpiod_edge_event)
PHPGD_HANDLE_METHODS(gpiod_edge_event_buffer)

void phpgd_register_edge_event(int module_number)
{
	register_edge_event_symbols(module_number);
	phpgd_ce_gpiod_edge_event = register_class_gpiod_edge_event();
	phpgd_handle_setup(phpgd_ce_gpiod_edge_event);
	phpgd_ce_gpiod_edge_event_buffer = register_class_gpiod_edge_event_buffer();
	phpgd_handle_setup(phpgd_ce_gpiod_edge_event_buffer);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

ZEND_FUNCTION(gpiod_edge_event_free)
{
	zval *event_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(event_zv, phpgd_ce_gpiod_edge_event)
	ZEND_PARSE_PARAMETERS_END();

	if (!PHPGD_PROBE_OFF("gpiod-edge-event-borrowed-free") && phpgd_borrowed(event_zv)) {
		zend_argument_value_error(1, "is in its buffer's memory: gpiod_edge_event_buffer_free() frees it"); /* binding:gpiod-edge-event-borrowed-free */
		RETURN_THROWS();
	}
	/* NULL is a no-op in gpiod_edge_event_free. */
	gpiod_edge_event_free(phpgd_handle_ptr(event_zv));
	phpgd_released(event_zv);
}

ZEND_FUNCTION(gpiod_edge_event_copy)
{
	zval *event_zv;
	struct gpiod_edge_event *event, *result;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(event_zv, phpgd_ce_gpiod_edge_event)
	ZEND_PARSE_PARAMETERS_END();

	event = phpgd_live(event_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = gpiod_edge_event_copy(event);
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_edge_event);
}

ZEND_FUNCTION(gpiod_edge_event_get_event_type)
{
	zval *event_zv;
	struct gpiod_edge_event *event;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(event_zv, phpgd_ce_gpiod_edge_event)
	ZEND_PARSE_PARAMETERS_END();

	event = phpgd_live(event_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_edge_event_get_event_type(event));
}

ZEND_FUNCTION(gpiod_edge_event_get_timestamp_ns)
{
	zval *event_zv;
	struct gpiod_edge_event *event;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(event_zv, phpgd_ce_gpiod_edge_event)
	ZEND_PARSE_PARAMETERS_END();

	event = phpgd_live(event_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	uint64_t timestamp_ns = gpiod_edge_event_get_timestamp_ns(event);
#if SIZEOF_ZEND_LONG == 4
	/* A 32-bit zend_long holds 2.1 seconds of nanoseconds: a float there, as hrtime(true) returns. */
	RETURN_DOUBLE((double) timestamp_ns);
#else
	RETURN_LONG((zend_long) timestamp_ns);
#endif
}

ZEND_FUNCTION(gpiod_edge_event_get_line_offset)
{
	zval *event_zv;
	struct gpiod_edge_event *event;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(event_zv, phpgd_ce_gpiod_edge_event)
	ZEND_PARSE_PARAMETERS_END();

	event = phpgd_live(event_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_edge_event_get_line_offset(event));
}

ZEND_FUNCTION(gpiod_edge_event_get_global_seqno)
{
	zval *event_zv;
	struct gpiod_edge_event *event;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(event_zv, phpgd_ce_gpiod_edge_event)
	ZEND_PARSE_PARAMETERS_END();

	event = phpgd_live(event_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_edge_event_get_global_seqno(event));
}

ZEND_FUNCTION(gpiod_edge_event_get_line_seqno)
{
	zval *event_zv;
	struct gpiod_edge_event *event;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(event_zv, phpgd_ce_gpiod_edge_event)
	ZEND_PARSE_PARAMETERS_END();

	event = phpgd_live(event_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_edge_event_get_line_seqno(event));
}

ZEND_FUNCTION(gpiod_edge_event_buffer_new)
{
	zend_long capacity_zl;
	size_t capacity;
	struct gpiod_edge_event_buffer *result;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(capacity_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpgd_size(capacity_zl, 1, &capacity)) {
		RETURN_THROWS();
	}
	result = gpiod_edge_event_buffer_new(capacity);
	PHPGD_FAILED(result == NULL);
	phpgd_box(return_value, result, phpgd_ce_gpiod_edge_event_buffer);
}

ZEND_FUNCTION(gpiod_edge_event_buffer_get_capacity)
{
	zval *buffer_zv;
	struct gpiod_edge_event_buffer *buffer;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(buffer_zv, phpgd_ce_gpiod_edge_event_buffer)
	ZEND_PARSE_PARAMETERS_END();

	buffer = phpgd_live(buffer_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_edge_event_buffer_get_capacity(buffer));
}

ZEND_FUNCTION(gpiod_edge_event_buffer_free)
{
	zval *buffer_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(buffer_zv, phpgd_ce_gpiod_edge_event_buffer)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in gpiod_edge_event_buffer_free. */
	gpiod_edge_event_buffer_free(phpgd_handle_ptr(buffer_zv));
	phpgd_released(buffer_zv);
}

ZEND_FUNCTION(gpiod_edge_event_buffer_get_event)
{
	zval *buffer_zv;
	struct gpiod_edge_event_buffer *buffer;
	zend_long index_zl;
	size_t index;
	struct gpiod_edge_event *result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(buffer_zv, phpgd_ce_gpiod_edge_event_buffer)
		Z_PARAM_LONG(index_zl)
	ZEND_PARSE_PARAMETERS_END();

	buffer = phpgd_live(buffer_zv, 1);
	if (EG(exception) || !phpgd_size(index_zl, 2, &index)) {
		RETURN_THROWS();
	}
	result = gpiod_edge_event_buffer_get_event(buffer, index);
	PHPGD_FAILED(result == NULL);
	/* The event lies in the buffer and goes with it. */
	phpgd_box_borrowed(return_value, result, phpgd_ce_gpiod_edge_event, buffer);
}

ZEND_FUNCTION(gpiod_edge_event_buffer_get_num_events)
{
	zval *buffer_zv;
	struct gpiod_edge_event_buffer *buffer;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(buffer_zv, phpgd_ce_gpiod_edge_event_buffer)
	ZEND_PARSE_PARAMETERS_END();

	buffer = phpgd_live(buffer_zv, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG((zend_long) gpiod_edge_event_buffer_get_num_events(buffer));
}
