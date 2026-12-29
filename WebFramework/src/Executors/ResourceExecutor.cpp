#include "Executors/ResourceExecutor.h"

#include <HttpBuilder.h>
#include <JsonArrayWrapper.h>

#include "Rendering/MDRenderer.h"
#include "Framework/WebFrameworkConstants.h"
#include "Exceptions/FileDoesNotExistException.h"
#include "Exceptions/BadRequestException.h"
#include "WFDP/CXXDynamicFunction.h"
#include "WFDP/CCDynamicFunction.h"
#include "Utility/ExecutorsUtility.h"
#include "Utility/Utils.h"
#include "Assets/HtmlErrors.h"
#include "Exceptions/ForbiddenException.h"

#ifdef __WITH_PYTHON_EXECUTORS__
#include "WFDP/PythonDynamicFunction.h"
#endif

#ifdef __WITH_DOTNET_EXECUTORS__
#include "WFDP/CSharpDynamicFunction.h"
#endif

enum HtmlErrors
{
	badRequest400,
	forbidden403,
	notFound404,
	internalServerError500,
	badGateway502,
	HtmlErrorsSize
};

static constexpr std::array<std::string_view, HtmlErrors::HtmlErrorsSize> htmlErrorsData =
{
	framework::asset::getBadRequestError(),
	framework::asset::getForbiddenError(),
	framework::asset::getNotFoundError(),
	framework::asset::getInternalServerError(),
	framework::asset::getBadGatewayError()
};

static constexpr std::array<std::pair<std::string_view, std::string_view>, 15> contentTypes =
{
	std::make_pair(".css", "text/css"),
	std::make_pair(".js", "application/javascript"),
	std::make_pair(".html", "text/html; charset=utf-8"),
	std::make_pair(".md", "text/html; charset=utf-8"),
	std::make_pair(".avif", "image/avif"),
	std::make_pair(".png", "image/png"),
	std::make_pair(".jpeg", "image/jpeg"),
	std::make_pair(".jpg", "image/jpeg"),
	std::make_pair(".svg", "image/svg+xml"),
	std::make_pair(".webp", "image/webp"),
	std::make_pair(".woff2", "font/woff2"),
	std::make_pair(".json", "application/json"),
	std::make_pair(".txt", "text/plain; charset=utf-8"),
	std::make_pair(".pdf", "applications/pdf"),
	std::make_pair(".xml", "applications/xml")
};

static void addContentType(std::string_view extension, framework::interfaces::IHttpResponse& response);

namespace framework
{
	void ResourceExecutor::loadStaticRenderers()
	{
		std::unique_ptr<interfaces::IStaticFileRenderer> mdRenderer = std::make_unique<MDRenderer>();

		staticRenderers.try_emplace(mdRenderer->getExtension(), move(mdRenderer));
	}

	void ResourceExecutor::loadBinaryAssets(const json::JsonObject& webFrameworkObject, const utility::AdditionalServerSettings& additionalSettings, std::shared_ptr<threading::ThreadPool> threadPool)
	{
		std::vector<json::JsonObject> binaryAssets;

		if (webFrameworkObject.tryGet<std::vector<json::JsonObject>>(json_settings::binaryAssetsKey, binaryAssets))
		{
			for (const json::JsonObject& binaryAsset : binaryAssets)
			{
				if (binaryAsset.is<std::string>())
				{
					singleBinaryAssetProviders.emplace_back(additionalSettings.assetsPaths, threadPool, binaryAsset.get<std::string>(), true);

					if (Log::isValid())
					{
						Log::info<logging::message::addBinaryAsset, logging::category::resource>(binaryAsset.get<std::string>(), true);
					}
				}
				else
				{
					const std::string& path = binaryAsset[json_settings::pathKey].get<std::string>();
					bool fullyLoad = false;

					binaryAsset.tryGet<bool>(json_settings::fullyLoadKey, fullyLoad);

					singleBinaryAssetProviders.emplace_back(additionalSettings.assetsPaths, threadPool, path, fullyLoad);

					if (Log::isValid())
					{
						Log::info<logging::message::addBinaryAsset, logging::category::resource>(path, fullyLoad);
					}
				}
			}
		}
	}

	void ResourceExecutor::loadProtectedAssetsList(const json::JsonObject& webFrameworkObject)
	{
		if (std::vector<json::JsonObject> temp; webFrameworkObject.tryGet<std::vector<json::JsonObject>>(json_settings::protectedAssetsKey, temp))
		{
			std::vector<std::string> assets = json::utility::JsonArrayWrapper(temp).as<std::string>();

			if (Log::isValid())
			{
				for (std::string_view asset : assets)
				{
					Log::info<logging::message::addProtectedAsset, logging::category::resource>(asset);
				}
			}

			protectedAssets.insert_range(std::move(assets));
		}
	}

	void ResourceExecutor::applyExceptionSettings(const json::JsonObject& webFrameworkObject)
	{
		webFrameworkObject.tryGet<bool>(json_settings::enableExceptionMessagesKey, enableExceptionMessages);
	}

	void ResourceExecutor::runStaticRenderer(std::string_view filePath, std::string& result, std::string* extension)
	{
		std::string tempExtension = std::filesystem::path(filePath).extension().string();

		if (auto renderer = staticRenderers.find(tempExtension); renderer != staticRenderers.end())
		{
			result = renderer->second->render(result);
		}

		if (extension)
		{
			*extension = std::move(tempExtension);
		}
	}

	ResourceExecutor::ResourceExecutor(const json::JsonParser& configuration, const utility::AdditionalServerSettings& additionalSettings, std::shared_ptr<threading::ThreadPool> threadPool) :
		defaultAssetProvider(additionalSettings.assetsPaths, threadPool),
		wfdpRenderer(additionalSettings.templatesPath, additionalSettings.dynamicFunctionValidation),
#ifdef NDEBUG
		enableExceptionMessages(false)
#else
		enableExceptionMessages(true)
#endif
	{
		file_manager::FileManager::getInstance().getCache().setCacheSize(additionalSettings.cachingSize);

		for (const std::filesystem::path& assetsPath : additionalSettings.assetsPaths)
		{
			if (!std::filesystem::exists(assetsPath))
			{
				std::filesystem::create_directories(assetsPath);
			}
		}

		if (!std::filesystem::exists(wfdpRenderer.getPathToTemplates()))
		{
			std::filesystem::create_directories(wfdpRenderer.getPathToTemplates());
		}

		const json::JsonObject& webFrameworkObject = configuration.get<json::JsonObject>(json_settings::webFrameworkObject);

		this->loadStaticRenderers();
		this->loadBinaryAssets(webFrameworkObject, additionalSettings, threadPool);
		this->loadProtectedAssetsList(webFrameworkObject);
		this->applyExceptionSettings(webFrameworkObject);
	}

	void ResourceExecutor::notFoundError(interfaces::IHttpResponse& response, const std::exception* exception) const
	{
		std::string_view message = htmlErrorsData[HtmlErrors::notFound404];

		if (enableExceptionMessages && exception)
		{
			std::string exceptionMessage = std::format("{} Exception: {}", message, exception->what());

			response.setBody(exceptionMessage.data(), exceptionMessage.size());
		}
		else
		{
			response.setBody(message.data(), message.size());
		}

		response.setResponseCode(static_cast<int64_t>(web::ResponseCodes::notFound));
	}

	void ResourceExecutor::badRequestError(interfaces::IHttpResponse& response, const std::exception* exception) const
	{
		std::string_view message = htmlErrorsData[HtmlErrors::badRequest400];

		if (enableExceptionMessages && exception)
		{
			std::string exceptionMessage = std::format("{} Exception: {}", message, exception->what());

			response.setBody(exceptionMessage.data(), exceptionMessage.size());
		}
		else
		{
			response.setBody(message.data(), message.size());
		}

		response.setResponseCode(static_cast<int64_t>(web::ResponseCodes::badRequest));
	}

	void ResourceExecutor::forbiddenError(interfaces::IHttpResponse& response, const std::exception* exception) const
	{
		std::string_view message = htmlErrorsData[HtmlErrors::forbidden403];

		if (enableExceptionMessages && exception)
		{
			std::string exceptionMessage = std::format("{} Exception: {}", message, exception->what());

			response.setBody(exceptionMessage.data(), exceptionMessage.size());
		}
		else
		{
			response.setBody(message.data(), message.size());
		}

		response.setResponseCode(static_cast<int64_t>(web::ResponseCodes::forbidden));
	}

	void ResourceExecutor::internalServerError(interfaces::IHttpResponse& response, const std::exception* exception) const
	{
		std::string_view message = htmlErrorsData[HtmlErrors::internalServerError500];

		if (enableExceptionMessages && exception)
		{
			std::string exceptionMessage = std::format("{} Exception: {}", message, exception->what());

			response.setBody(exceptionMessage.data(), exceptionMessage.size());
		}
		else
		{
			response.setBody(message.data(), message.size());
		}

		response.setResponseCode(static_cast<int64_t>(web::ResponseCodes::internalServerError));
	}

	void ResourceExecutor::badGatewayError(interfaces::IHttpResponse& response, const std::exception* exception) const
	{
		std::string_view message = htmlErrorsData[HtmlErrors::badGateway502];

		if (enableExceptionMessages && exception)
		{
			std::string exceptionMessage = std::format("{} Exception: {}", message, exception->what());

			response.setBody(exceptionMessage.data(), exceptionMessage.size());
		}
		else
		{
			response.setBody(message.data(), message.size());
		}

		response.setResponseCode(static_cast<int64_t>(web::ResponseCodes::badGateway));
	}

	bool ResourceExecutor::fileExist(const std::filesystem::path& filePath) const
	{
		if (utility::escapeFromAssets(filePath.string()))
		{
			return false;
		}

		if (std::ranges::any_of(singleBinaryAssetProviders, [&filePath](const asset::SingleBinaryAssetProvider& provider) { return provider.exists(filePath); }))
		{
			return true;
		}

		return defaultAssetProvider.exists(filePath);
	}

	bool ResourceExecutor::getIsCaching() const
	{
		return file_manager::FileManager::getInstance().getCache().getCacheSize();
	}

	void ResourceExecutor::sendStaticFile(std::string_view filePath, interfaces::IHttpResponse& response, std::string_view fileName)
	{
		if (utility::escapeFromAssets(filePath))
		{
			this->forbiddenError(response);

			return;
		}

		std::string result = this->getFile(filePath);
		std::string extension;

		if (fileName.size())
		{
			response.addHeader("Content-Disposition", std::format(R"(attachment; filename="{}")", fileName).data());
		}

		this->runStaticRenderer(filePath, result, &extension);

		addContentType(extension, response);

		response.setBody(result.data(), result.size());

		if (Log::isValid())
		{
			Log::info<logging::message::requestStaticFile, logging::category::resource>(filePath);
		}
	}

	void ResourceExecutor::sendDynamicFile(std::string_view filePath, interfaces::IHttpResponse& response, const void* arguments, std::string_view fileName)
	{
		if (utility::escapeFromAssets(filePath))
		{
			this->forbiddenError(response);

			return;
		}

		std::string result = this->getFile(filePath);
		std::string extension;

		wfdpRenderer.run(arguments, result);

		if (fileName.size())
		{
			response.addHeader("Content-Disposition", std::format(R"(attachment; filename="{}")", fileName).data());
		}

		this->runStaticRenderer(filePath, result, &extension);

		addContentType(extension, response);

		response.setBody(result.data(), result.size());

		if (Log::isValid())
		{
			Log::info<logging::message::requestDynamicFile, logging::category::resource>(filePath);
		}
	}

	void ResourceExecutor::processDynamicFile(std::string& data, const void* arguments)
	{
		wfdpRenderer.run(arguments, data);
	}

	void ResourceExecutor::registerDynamicFunction(std::string_view functionName, std::string_view apiType, const std::any& function)
	{
		static const std::unordered_map<std::string_view, std::function<std::unique_ptr<DynamicFunction>(const std::any&)>> apiDynamicFunctions =
		{
			{ json_settings::cxxExecutorKey,[](const std::any& function) { return std::make_unique<CXXDynamicFunction>(std::any_cast<void*>(function)); } },
			{ json_settings::ccExecutorKey,[](const std::any& function) { return std::make_unique<CCDynamicFunction>(std::any_cast<void*>(function)); } },
#ifdef __WITH_PYTHON_EXECUTORS__
			{ json_settings::pythonExecutorKey, [](const std::any& function) { return std::make_unique<PythonDynamicFunction>(std::any_cast<void*>(function)); } },
#endif
#ifdef __WITH_DOTNET_EXECUTORS__
			{ json_settings::csharpExecutorKey, [](const std::any& function) { return std::make_unique<CSharpDynamicFunction>(std::any_cast<char*>(function)); } },
#endif
		};

		if (Log::isValid())
		{
			Log::info<logging::message::registerFunction, logging::category::dynamicFunction>(functionName, apiType);
		}

		wfdpRenderer.registerDynamicFunction(functionName, apiDynamicFunctions.at(apiType)(function));
	}

	void ResourceExecutor::unregisterDynamicFunction(std::string_view functionName)
	{
		wfdpRenderer.unregisterDynamicFunction(functionName);
	}

	bool ResourceExecutor::isDynamicFunctionRegistered(std::string_view functionName)
	{
		return wfdpRenderer.isDynamicFunctionRegistered(functionName);
	}

	std::string ResourceExecutor::getFile(std::string_view filePath)
	{
		if (utility::escapeFromAssets(filePath))
		{
			throw exceptions::ForbiddenException(filePath);
		}

		std::string result;

		for (asset::SingleBinaryAssetProvider& provider : singleBinaryAssetProviders)
		{
			if (provider.exists(filePath))
			{
				provider.getAsset(filePath, result);

				break;
			}
		}

		if (result.empty())
		{
			defaultAssetProvider.getAsset(filePath, result);
		}

		return result;
	}

	std::unique_ptr<std::istream> ResourceExecutor::getFileStream(std::string_view filePath)
	{
		if (utility::escapeFromAssets(filePath))
		{
			throw exceptions::ForbiddenException(filePath);
		}

		std::unique_ptr<std::istream> result;

		for (asset::SingleBinaryAssetProvider& provider : singleBinaryAssetProviders)
		{
			if (provider.exists(filePath))
			{
				result = provider.getAssetStream(filePath);

				break;
			}
		}

		if (!result)
		{
			result = defaultAssetProvider.getAssetStream(filePath);
		}

		return result;
	}

	const std::unordered_map<std::string_view, std::unique_ptr<interfaces::IStaticFileRenderer>, interfaces::InsensitiveStringViewHash, interfaces::InsensitiveStringViewEqual>& ResourceExecutor::getStaticRenderers() const
	{
		return staticRenderers;
	}

	void ResourceExecutor::doGet(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response)
	{
		if (protectedAssets.contains(request.getRawParameters()))
		{
			this->forbiddenError(response);

			return;
		}

		request.sendAssetFile(request.getRawParameters(), &response);
	}

	void ResourceExecutor::doPost(interfaces::IHttpRequest& request, interfaces::IHttpResponse& response) //-V524
	{
		if (protectedAssets.contains(request.getRawParameters()))
		{
			this->forbiddenError(response);

			return;
		}

		request.sendAssetFile(request.getRawParameters(), &response);
	}
}

void addContentType(std::string_view extension, framework::interfaces::IHttpResponse& response)
{
	if (auto it = std::ranges::find_if(contentTypes, [extension](const auto& contentType) { return contentType.first == extension; }); it != contentTypes.end())
	{
		response.addHeader(web::HttpParser::contentTypeHeader.data(), it->second.data());
	}
}
