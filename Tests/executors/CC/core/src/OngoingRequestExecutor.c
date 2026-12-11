#include <executors/executor.h>

typedef struct
{
	int32_t current_value;
	json_object_t data;
} OngoingRequestExecutor;

DEFINE_EXECUTOR(OngoingRequestExecutor, STATEFUL_EXECUTOR)

DEFINE_EXECUTOR_INIT(OngoingRequestExecutor)
{
	OngoingRequestExecutor* self = (OngoingRequestExecutor*)executor;

	self->current_value = 0;

	wf_create_json_object(&self->data);
}

DEFINE_EXECUTOR_METHOD(OngoingRequestExecutor, GET_METHOD, request, response)
{
	OngoingRequestExecutor* self = (OngoingRequestExecutor*)executor;
	json_object_t value;

	switch (self->current_value)
	{
	case 0:
	case 1:
	case 2:
		wf_emplace_json_object(&self->data, &value);

		wf_set_json_object_integer(&value, ++self->current_value);

	default:
		break;
	}

	if (self->current_value == 3)
	{
		json_builder_t builder;

		wf_create_json_builder(&builder);
		wf_append_json_builder_object(builder, "data", &self->data);

		wf_set_json_body(response, builder);

		wf_set_request_state(request, complete);

		wf_delete_json_builder(builder);
	}
	else
	{
		wf_set_request_state(request, in_progress);
	}
}

DEFINE_EXECUTOR_DESTROY(OngoingRequestExecutor)
{
	OngoingRequestExecutor* self = (OngoingRequestExecutor*)executor;

	wf_delete_json_object(&self->data);
}
