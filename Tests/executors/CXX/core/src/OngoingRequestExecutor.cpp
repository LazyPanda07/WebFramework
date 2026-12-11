#include "OngoingRequestExecutor.h"

void OngoingRequestExecutor::init(const framework::utility::ExecutorSettings& settings)
{
	currentValue = 0;
}

void OngoingRequestExecutor::doGet(framework::HttpRequest& request, framework::HttpResponse& response)
{
	switch (currentValue)
	{
	case 0:
	case 1:
	case 2:
		data.emplace_back(++currentValue);

	default:
		break;
	}

	if (currentValue == 3)
	{
		framework::JsonBuilder builder;

		builder["data"] = data;

		response.setBody(builder);

		request.setRequestState(framework::RequestState::complete);
	}
	else
	{
		request.setRequestState(framework::RequestState::inProgress);
	}
}

DEFINE_EXECUTOR(OngoingRequestExecutor)
