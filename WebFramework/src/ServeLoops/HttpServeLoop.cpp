#include "ServeLoops/HttpServeLoop.h"

#include "Utility/LargeFileHandlers/MultithreadedHandler.h"
#include "Utility/LargeFileHandlers/ThreadPoolHandler.h"
#include "Encoders/Encoder.h"

namespace framework::serve_loop
{
	void HttpServeLoop::init
	(
		const HttpServeRequest& serveRequest,
		SessionsManager& manager,
		BaseWebServer& server,
		ExecutorsManager& executorsManager,
		sockaddr address,
		const utility::AdditionalServerSettings& additionalSettings,
		std::queue<std::unique_ptr<event::ServeEvent>>& events,
		uint16_t port,
		std::string_view webServerType
	)
	{
		web::http::HttpNetwork& network = stream.getNetwork<web::http::HttpNetwork>();

		if (webServerType == json_settings_values::multiThreadedWebServerTypeValue)
		{
			network.setLargeBodyHandler<utility::MultithreadedHandler>(additionalSettings.largeBodyPacketSize, network, manager, server, resources, resources, address, stream, executorsManager, executors, port);
		}
		else if (webServerType == json_settings_values::threadPoolWebServerTypeValue)
		{
			network.setLargeBodyHandler<utility::ThreadPoolHandler>(additionalSettings.largeBodyPacketSize, network, manager, server, resources, resources, address, stream, executorsManager, executors, port);
		}

		network.setLargeBodySizeThreshold(additionalSettings.largeBodySizeThreshold);

		chain =
		{
			[this, isThreadPool = webServerType == json_settings_values::threadPoolWebServerTypeValue, &largeBodyHandler = stream.getNetwork<web::http::HttpNetwork>().getLargeBodyHandler()](ExecutorServer::ServiceState& state)
			{
				if (request.getRequestState() == interfaces::RequestState::inProgress)
				{
					return;
				}

				if (isThreadPool)
				{
					if (largeBodyHandler.isRunning())
					{
						state = ExecutorServer::ServiceState::skipResponse;

						return;
					}
					if (!this->getStream().getNetwork().isDataAvailable())
					{
						if (request.getRequestState() == interfaces::RequestState::waitRequest)
						{
							state = ExecutorServer::ServiceState::skipResponse;
						}

						return;
					}
				}

				stream >> request;

				request.setRequestState(interfaces::RequestState::complete);

				if (stream.eof()) // request may be empty
				{
					state = ExecutorServer::ServiceState::error;
				}
				else
				{
					state = largeBodyHandler.isRunning() ? ExecutorServer::ServiceState::skipResponse : ExecutorServer::ServiceState::success;
				}
			},
			std::bind(serveRequest, std::ref(request), std::ref(response), std::ref(executors), std::ref(events), std::placeholders::_1),
			[this](ExecutorServer::ServiceState& state)
			{
				if (request.getRequestState() == interfaces::RequestState::inProgress)
				{
					return;
				}

				if (size_t bodySize = response.getBodySize())
				{
					constexpr std::string_view acceptEncodingHeader = "Accept-Encoding";
					constexpr std::string_view contentEncodingHeader = "Content-Encoding";

					if (const char* header = request.getHeaderValue(acceptEncodingHeader.data(), false))
					{
						std::unique_ptr<encoders::Encoder> encoder = encoders::Encoder::getSupportedEncoder(header);

						if (encoder)
						{
							std::string_view body(response.getBody(), bodySize);

							response.addHeader(contentEncodingHeader.data(), encoder->getName().data());

							response.setBody(encoder->encode(body));
						}
					}
				}

				stream << response;

				if (const char* header = request.getHeaderValue("Connection", false))
				{
					constexpr std::string_view close = "close";

					if (header == close)
					{
						state = ExecutorServer::ServiceState::close;
					}
				}

				request.setRequestState(interfaces::RequestState::waitRequest);
			}
		};
	}

	bool HttpServeLoop::run()
	{
		const void* lastChainTask = &*chain.rbegin();
		const std::function<void(ExecutorServer::ServiceState&)>* task = &chain.front();

		if (request.getRequestState() == interfaces::RequestState::waitRequest)
		{
			response.setDefault();
		}

		while (task)
		{
			switch (serveTask(stream, request, response, resources, *task))
			{
			case ExecutorServer::ServiceState::success:
				task = task == lastChainTask ? nullptr : task + 1;

				break;

			case ExecutorServer::ServiceState::skipResponse:
				request.setRequestState(interfaces::RequestState::waitRequest);

				task = nullptr;

				break;

			case ExecutorServer::ServiceState::error:
				request.setRequestState(interfaces::RequestState::waitRequest);

				return true;

			case ExecutorServer::ServiceState::close:
				return true;
			}
		}

		return false;
	}

	HttpServeLoop::HttpServeLoop
	(
		streams::IOSocketStream&& stream,
		ResourceExecutor& resources,
		const HttpServeTaskSignature& serveTask,
		const HttpServeRequest& serveRequest,
		SessionsManager& manager,
		BaseWebServer& server,
		ExecutorsManager& executorsManager,
		sockaddr address,
		const utility::AdditionalServerSettings& additionalSettings,
		std::queue<std::unique_ptr<event::ServeEvent>>& events,
		uint16_t port,
		std::string_view webServerType
	) :
		ServeLoop(std::move(stream), resources),
		serveTask(serveTask),
		request(manager, server, resources, resources, address, this->stream, port)
	{
		this->init(serveRequest, manager, server, executorsManager, address, additionalSettings, events, port, webServerType);

		request.setRequestState(interfaces::RequestState::waitRequest);
	}
}
