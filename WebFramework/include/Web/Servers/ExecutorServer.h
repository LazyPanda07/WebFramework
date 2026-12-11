#pragma once

#include "Framework/WebFrameworkPlatform.h"

#include <MultiLocalizationManager.h>
#include <IOSocketStream.h>

#include "Managers/ExecutorsManager.h"
#include "Managers/SessionsManager.h"
#include "Utility/AdditionalServerSettings.h"
#include "Utility/LargeFileHandlers/BaseLargeBodyHandler.h"
#include "Web/HttpRequestImplementation.h"

namespace framework
{
	class ExecutorServer
	{
	public:
		enum class ServiceState
		{
			success,
			skipResponse,
			error,
			close
		};

	protected:
		utility::AdditionalServerSettings additionalSettings;
		std::unique_ptr<ExecutorsManager> executorsManager;
		SessionsManager sessionsManager;
		std::shared_ptr<ResourceExecutor> resources;

	protected:
		static ServiceState serveTask(streams::IOSocketStream& stream, HttpRequestImplementation& request, HttpResponseImplementation& response, ResourceExecutor& resources, const std::function<void(ServiceState&)>& task);

	public:
		ExecutorServer
		(
			const json::JsonParser& configuration,
			std::unordered_map<std::string, utility::JSONSettingsParser::ExecutorSettings>&& executorsSettings,
			const std::vector<std::string>& pathToSources,
			const utility::AdditionalServerSettings& additionalSettings,
			std::shared_ptr<threading::ThreadPool> threadPool
		);

		std::shared_ptr<ResourceExecutor> getResourceExecutor() const;

		ExecutorsManager& getExecutorsManager();

		virtual ~ExecutorServer() = default;
	};
}
