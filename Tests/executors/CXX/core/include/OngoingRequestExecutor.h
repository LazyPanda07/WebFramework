#pragma once

#include <Executors/StatefulExecutor.hpp>

class OngoingRequestExecutor : public framework::StatefulExecutor
{
private:
	framework::JsonObject data;
	int32_t currentValue;

public:
	void init(const framework::utility::ExecutorSettings& settings) override;

	void doGet(framework::HttpRequest& request, framework::HttpResponse& response) override;
};
