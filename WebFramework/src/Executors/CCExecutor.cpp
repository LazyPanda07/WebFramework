#include "Executors/CCExecutor.h"

#include "Exceptions/NotImplementedException.h"

namespace framework
{
	template<typename T, typename... Args>
	void CCExecutor::callBindedMethodFunction(const T& function, std::string_view functionName, Args&&... args) const requires std::invocable<T, Args...>
	{
		if (function)
		{
			function(std::forward<Args>(args)...);
		}
		else
		{
			throw exceptions::NotImplementedException(executorName, functionName);
		}
	}

	CCExecutor::CCExecutor(HMODULE module, void* implementation, std::string_view executorName) :
		implementation(implementation),
		executorName(executorName),
		initFunction(utility::load<InitExecutorSignature>(module, std::format("web_framework_cc_executor_init_{}", executorName))),
		doPostFunction(utility::load<DoMethodSignature>(module, std::format("web_framework_cc_do_POST_METHOD_{}", executorName))),
		doGetFunction(utility::load<DoMethodSignature>(module, std::format("web_framework_cc_do_GET_METHOD_{}", executorName))),
		doHeadFunction(utility::load<DoMethodSignature>(module, std::format("web_framework_cc_do_HEAD_METHOD_{}", executorName))),
		doPutFunction(utility::load<DoMethodSignature>(module, std::format("web_framework_cc_do_PUT_METHOD_{}", executorName))),
		doDeleteFunction(utility::load<DoMethodSignature>(module, std::format("web_framework_cc_do_DELETE_METHOD_{}", executorName))),
		doPatchFunction(utility::load<DoMethodSignature>(module, std::format("web_framework_cc_do_PATCH_METHOD_{}", executorName))),
		doOptionsFunction(utility::load<DoMethodSignature>(module, std::format("web_framework_cc_do_OPTIONS_METHOD_{}", executorName))),
		doTraceFunction(utility::load<DoMethodSignature>(module, std::format("web_framework_cc_do_TRACE_METHOD_{}", executorName))),
		doConnectFunction(utility::load<DoMethodSignature>(module, std::format("web_framework_cc_do_CONNECT_METHOD_{}", executorName))),
		doQueryFunction(utility::load<DoMethodSignature>(module, std::format("web_framework_cc_do_QUERY_METHOD_{}", executorName))),
		getTypeFunction(utility::load<GetTypeSignature>(module, std::format("web_framework_cc_get_type_{}", executorName))),
		destroyFunction(utility::load<DestroySignature>(module, std::format("web_framework_cc_destroy_executor_{}", executorName))),
		deleteFunction(utility::load<DeleteSignature>(module, std::format("web_framework_cc_delete_executor_{}", executorName)))
	{
		if (!initFunction)
		{
			initFunction = [](void*, const void*) {};
		}

		if (!destroyFunction)
		{
			destroyFunction = [](void*) {};
		}
	}

	void CCExecutor::init(const utility::JSONSettingsParser::ExecutorSettings& settings)
	{
		Executor::init(settings);

		initFunction(implementation, &settings);
	}

	void CCExecutor::doPost(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		this->callBindedMethodFunction(doPostFunction, __func__, implementation, &request, &response);
	}

	void CCExecutor::doGet(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		this->callBindedMethodFunction(doGetFunction, __func__, implementation, &request, &response);
	}

	void CCExecutor::doHead(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		this->callBindedMethodFunction(doHeadFunction, __func__, implementation, &request, &response);
	}

	void CCExecutor::doPut(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		this->callBindedMethodFunction(doPutFunction, __func__, implementation, &request, &response);
	}

	void CCExecutor::doDelete(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		this->callBindedMethodFunction(doDeleteFunction, __func__, implementation, &request, &response);
	}

	void CCExecutor::doPatch(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		this->callBindedMethodFunction(doPatchFunction, __func__, implementation, &request, &response);
	}

	void CCExecutor::doOptions(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		if (doOptionsFunction)
		{
			doOptionsFunction(implementation, &request, &response);
		}
		else
		{
			Executor::doOptions(request, response);
		}
	}

	void CCExecutor::doTrace(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		if (doTraceFunction)
		{
			doTraceFunction(implementation, &request, &response);
		}
		else
		{
			Executor::doTrace(request, response);
		}
	}

	void CCExecutor::doConnect(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		this->callBindedMethodFunction(doConnectFunction, __func__, implementation, &request, &response);
	}

	void CCExecutor::doQuery(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response) const
	{
		this->callBindedMethodFunction(doQueryFunction, __func__, implementation, &request, &response);
	}

	utility::ExecutorType CCExecutor::getType() const
	{
		return static_cast<utility::ExecutorType>(getTypeFunction(implementation));
	}

	void CCExecutor::destroy()
	{
		utility::ExecutorType executorType = this->getType();

		if (executorType == utility::ExecutorType::stateful ||
			executorType == utility::ExecutorType::heavyOperationStateful)
		{
			destroyFunction(implementation);
		}
	}

	CCExecutor::~CCExecutor()
	{
		deleteFunction(implementation);
	}
}
