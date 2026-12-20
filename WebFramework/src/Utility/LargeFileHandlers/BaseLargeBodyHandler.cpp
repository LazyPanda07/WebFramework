#include "Utility/LargeFileHandlers/BaseLargeBodyHandler.h"

#include "Utility/Utils.h"

namespace framework::utility
{
	bool BaseLargeBodyHandler::handleChunk(std::string_view data)
	{
		request->updateLargeData(data.data(), data.size(), this->isLast());

		try
		{
			if (queryMethod)
			{
				std::invoke(*queryMethod, executor, *request, response);
			}
			else
			{
				std::invoke(method, executor, *request, response);
			}
		}
		catch (const std::exception& e)
		{
			if (Log::isValid())
			{
				Log::error<logging::message::largeBodyChunkException, logging::category::largeBodyHandler>(e.what());
			}

			return false;
		}

		return !static_cast<bool>(response);
	}

	void BaseLargeBodyHandler::onParseHeaders()
	{
		request = make_unique<HttpRequestImplementation>(sessionsManager, serverReference, staticResources, dynamicResources, clientAddr, stream, port);
		queryMethod = std::nullopt;
		response.setDefault();

		response.setIsValid(false);

		request->setParser(parser);

		executor = executorsManager.getOrCreateExecutor(*request, response, executors);
		method = Executor::getMethod(parser.getMethod(), queryMethod);
	}

	void BaseLargeBodyHandler::onFinishHandleChunks()
	{
		response.setIsValid(true);

		utility::processStreamOperation<logging::category::largeBodyHandler, utility::structs::SendOperation>(stream, response);
	}

	BaseLargeBodyHandler::BaseLargeBodyHandler
	(
		web::Network& network, SessionsManager& session, BaseWebServer& serverReference, interfaces::IStaticFile& staticResources, interfaces::IDynamicFile& dynamicResources,
		sockaddr clientAddr, streams::IOSocketStream& stream,
		ExecutorsManager& executorsManager, ExecutorsManager::StatefulExecutors& executors,
		uint16_t port
	) :
		LargeBodyHandler(network),
		sessionsManager(session),
		serverReference(serverReference),
		staticResources(staticResources),
		dynamicResources(dynamicResources),
		clientAddr(clientAddr),
		stream(stream),
		executorsManager(executorsManager),
		executors(executors),
		executor(nullptr),
		method(nullptr),
		port(port)
	{

	}
}
