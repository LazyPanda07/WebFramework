#pragma once

#include <Executors/HeavyOperationStatelessExecutor.hpp>

namespace framework
{
	class PyHeavyOperationStatelessExecutor : public HeavyOperationStatelessExecutor
	{
	public:
		PyHeavyOperationStatelessExecutor() = default;

		void init(const utility::ExecutorSettings& settings) override;

		void doPost(HttpRequest& request, HttpResponse& response) override;

		void doGet(HttpRequest& request, HttpResponse& response) override;

		void doHead(HttpRequest& request, HttpResponse& response) override;

		void doPut(HttpRequest& request, HttpResponse& response) override;

		void doDelete(HttpRequest& request, HttpResponse& response) override;

		void doPatch(HttpRequest& request, HttpResponse& response) override;

		void doOptions(HttpRequest& request, HttpResponse& response) override;

		void doTrace(HttpRequest& request, HttpResponse& response) override;

		void doConnect(HttpRequest& request, HttpResponse& response) override;

		void doQuery(HttpRequest& request, HttpResponse& response) const override;

		virtual ~PyHeavyOperationStatelessExecutor() = default;
	};
}

