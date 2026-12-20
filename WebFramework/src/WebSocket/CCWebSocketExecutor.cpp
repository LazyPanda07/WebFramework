#include "WebSocket/CCWebSocketExecutor.h"

namespace framework::web_socket
{
	CCWebSocketExecutor::CCWebSocketExecutor(HMODULE module, void* implementation, std::string_view executorName) :
		implementation(implementation),
		onReceiveFunction(utility::load<OnReceiveSignature>(module, std::format("web_framework_cc_web_socket_executor_on_receive_{}", executorName), true)),
		deleteFunction(utility::load<DeleteSignature>(module, std::format("web_framework_cc_delete_web_socket_executor_{}", executorName), true))
	{

	}

	std::optional<web::web_socket::Frame> CCWebSocketExecutor::onReceive(const web::web_socket::Frame& frame)
	{
		std::optional<web::web_socket::Frame> data;

		onReceiveFunction(implementation, &const_cast<web::web_socket::Frame&>(frame), &WebSocketExecutor::defaultSendData, &data);

		return data;
	}

	CCWebSocketExecutor::~CCWebSocketExecutor()
	{
		deleteFunction(implementation);

		implementation = nullptr;
	}
}
