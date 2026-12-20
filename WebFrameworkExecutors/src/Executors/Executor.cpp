#include "Executors/Executor.h"

#include <cstring>

#include <Strings.h>

static void isImplemented
(
	std::vector<std::string>& result,
	framework::interfaces::IHttpRequest& request,
	framework::interfaces::IHttpResponse& response,
	const std::string& methodName,
	void(framework::Executor::* method)(framework::interfaces::IHttpRequest&, framework::interfaces::IHttpResponse&),
	framework::Executor& executor
);

static void isImplemented
(
	std::vector<std::string>& result,
	framework::interfaces::IHttpRequest& request,
	framework::interfaces::IHttpResponse& response,
	const std::string& methodName,
	void(framework::Executor::* method)(framework::interfaces::IHttpRequest&, framework::interfaces::IHttpResponse&) const,
	framework::Executor& executor
);

namespace framework
{
	Executor::Executor() :
		supportWebSocket(false)
	{

	}

	void Executor::init(const utility::JSONSettingsParser::ExecutorSettings& settings)
	{
		supportWebSocket = settings.webSocketExecutorName.has_value();
	}

	void Executor::doPost(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		throw exceptions::NotImplementedException(typeid(*this).name(), __func__);
	}

	void Executor::doGet(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		throw exceptions::NotImplementedException(typeid(*this).name(), __func__);
	}

	void Executor::doHead(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		throw exceptions::NotImplementedException(typeid(*this).name(), __func__);
	}

	void Executor::doPut(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		throw exceptions::NotImplementedException(typeid(*this).name(), __func__);
	}

	void Executor::doDelete(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		throw exceptions::NotImplementedException(typeid(*this).name(), __func__);
	}

	void Executor::doPatch(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		throw exceptions::NotImplementedException(typeid(*this).name(), __func__);
	}

	void Executor::doOptions(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
#ifdef NDEBUG
		throw exceptions::NotImplementedException(typeid(*this).name(), __func__);
#endif

		std::vector<std::string> methods = { "OPTIONS" };
		std::string allowHeader;

		isImplemented(methods, request, response, "GET", &Executor::doGet, *this);
		isImplemented(methods, request, response, "POST", &Executor::doPost, *this);
		isImplemented(methods, request, response, "HEAD", &Executor::doHead, *this);
		isImplemented(methods, request, response, "PUT", &Executor::doPut, *this);
		isImplemented(methods, request, response, "DELETE", &Executor::doDelete, *this);
		isImplemented(methods, request, response, "PATCH", &Executor::doPatch, *this);
		isImplemented(methods, request, response, "TRACE", &Executor::doTrace, *this);
		isImplemented(methods, request, response, "CONNECT", &Executor::doConnect, *this);
		isImplemented(methods, request, response, "QUERY", &Executor::doQuery, *this);

		for (size_t i = 0; i < methods.size(); i++)
		{
			allowHeader += methods[i];

			if (i + 1 != methods.size())
			{
				allowHeader += ", ";
			}
		}

		response.addHeader("Allow", allowHeader.data());
	}

	void Executor::doTrace(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
#ifdef NDEBUG
		throw exceptions::NotImplementedException(typeid(*this).name(), __func__);
#endif

		const char* rawRequest = request.getRawRequest();

		response.setBody(rawRequest, std::strlen(rawRequest));
	}

	void Executor::doConnect(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		throw exceptions::NotImplementedException(typeid(*this).name(), __func__);
	}

	void Executor::doQuery(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response) const
	{
		throw exceptions::NotImplementedException(typeid(*this).name(), __func__);
	}

	void (Executor::* Executor::getMethod(std::string_view methodName, std::optional<decltype(&Executor::doQuery)>& queryMethod))(interfaces::IHttpRequest&, interfaces::IHttpResponse&)
	{
		static const ::utility::strings::string_based_unordered_map<void(Executor::*)(interfaces::IHttpRequest&, interfaces::IHttpResponse&)> methods =
		{
			{ "GET", &Executor::doGet },
			{ "POST", &Executor::doPost },
			{ "HEAD", &Executor::doHead },
			{ "PUT", &Executor::doPut },
			{ "DELETE", &Executor::doDelete },
			{ "PATCH", &Executor::doPatch },
			{ "OPTIONS",&Executor::doOptions },
			{ "TRACE", &Executor::doTrace },
			{ "CONNECT", &Executor::doConnect }
		};

		if (methodName == "QUERY")
		{
			queryMethod = &Executor::doQuery;

			return nullptr;
		}

		return methods.find(methodName)->second;
	}
}

void isImplemented
(
	std::vector<std::string>& result,
	framework::interfaces::IHttpRequest& request,
	framework::interfaces::IHttpResponse& response,
	const std::string& methodName,
	void(framework::Executor::* method)(framework::interfaces::IHttpRequest&, framework::interfaces::IHttpResponse&),
	framework::Executor& executor
)
{
	response.setDefault();

	try
	{
		std::invoke(method, executor, request, response);

		result.push_back(methodName);
	}
	catch (const framework::exceptions::NotImplementedException&)
	{

	}
	catch (...)
	{
		result.push_back(methodName);
	}
}

void isImplemented
(
	std::vector<std::string>& result,
	framework::interfaces::IHttpRequest& request,
	framework::interfaces::IHttpResponse& response,
	const std::string& methodName,
	void(framework::Executor::* method)(framework::interfaces::IHttpRequest&, framework::interfaces::IHttpResponse&) const,
	framework::Executor& executor
)
{
	response.setDefault();

	try
	{
		std::invoke(method, executor, request, response);

		result.push_back(methodName);
	}
	catch (const framework::exceptions::NotImplementedException&)
	{

	}
	catch (...)
	{
		result.push_back(methodName);
	}
}
