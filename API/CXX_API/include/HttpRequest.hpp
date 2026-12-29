#pragma once

#include <functional>
#include <algorithm>

#include "WebInterfaces/IHttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Utility/ChunkGenerator.hpp"
#include "JsonParser.hpp"
#include "Exceptions/WebFrameworkAPIException.hpp"
#include "DLLHandler.hpp"
#include "Databases/Database.hpp"
#include "Databases/Implementations/DefaultDatabase.hpp"
#include "Databases/Implementations/SqliteDatabase.hpp"
#include "Databases/Implementations/PostgresDatabase.hpp"
#include "Databases/Implementations/RedisDatabase.hpp"
#include "DynamicFunction.hpp"
#include "TaskBroker/TaskSerializer.hpp"
#include "TaskBroker/TaskBrokers.hpp"
#include "WebFramework.hpp"

namespace framework
{
	template<typename T>
	concept RouteParameterType = std::same_as<T, std::string> || std::integral<T> || std::floating_point<T>;

	template<typename T>
	concept DynamicFunctionImplementation = requires
	{
		{ std::string(T::dynamicFunctionImplementationName) } -> std::same_as<std::string>;
	};

	template<typename T>
	concept MessageBrokerImplementation = requires
	{
		{ std::string(T::taskBrokerName) } -> std::same_as<std::string>;
	};

	enum class RequestState : uint8_t
	{
		inProgress = 1,
		complete = 2
	};

	class Multipart
	{
	private:
		std::string name;
		std::optional<std::string> fileName;
		std::optional<std::string> contentType;
		std::string data;

	public:
		Multipart(const char* name, const char* fileName, const char* contentType, std::string_view data);

		const std::string& getName() const;

		const std::optional<std::string>& getFileName() const;

		const std::optional<std::string>& getContentType() const;

		const std::string& getData() const;

		~Multipart() = default;
	};

	struct LargeData
	{
		std::string_view dataPart;
		bool isLastPacket;

		LargeData(std::string_view dataPart, bool isLastPacket);
	};

	class HttpRequest
	{
	public:
		struct InsensitiveStringHash
		{
			size_t operator () (const std::string& value) const;
		};

		struct InsensitiveStringEqual
		{
			bool operator () (const std::string& left, const std::string& right) const;
		};

	public:
		using HeadersMap = std::unordered_map<std::string, std::string, InsensitiveStringHash, InsensitiveStringEqual>;

	private:
		interfaces::IHttpRequest* implementation;
		JsonParser json;
		HeadersMap headers;
		std::unordered_map<std::string, std::string> queryParameters;
		std::unordered_map<std::string, std::string> cookies;
		std::vector<Multipart> multiparts;
		std::vector<std::string> chunks;

	private:
		void initHeaders();

		void initQueryParameters();

		void initCookies();

		void initMultiparts();

		void initChunks();

	public:
		template<std::derived_from<exceptions::WebFrameworkAPIException> T>
		static bool isException(const std::exception& exception);

	public:
		interfaces::IHttpRequest* getImplementation() const;

	public:
		HttpRequest(interfaces::IHttpRequest* implementation);

		HttpRequest(const HttpRequest&) = delete;

		HttpRequest(HttpRequest&& other) noexcept;

		HttpRequest& operator =(const HttpRequest&) = delete;

		HttpRequest& operator =(HttpRequest&& other) noexcept;

		/// <summary>
		/// Parameters string from HTTP
		/// </summary>
		/// <returns>HTTP parameters</returns>
		std::string_view getRawParameters() const;

		/// <summary>
		/// HTTP request method
		/// </summary>
		/// <returns>HTTP method</returns>
		std::string_view getMethod() const;

		/// <summary>
		/// GET parameters
		/// </summary>
		/// <returns>GET parameters as map</returns>
		const std::unordered_map<std::string, std::string>& getQueryParameters() const;

		/// <summary>
		/// HTTP version
		/// </summary>
		/// <returns>HTTP version</returns>
		std::string getHTTPVersion() const;

		/// <summary>
		/// All HTTP headers
		/// </summary>
		/// <returns>HTTP headers as map</returns>
		const HeadersMap& getHeaders() const;

		/// <summary>
		/// HTTP request body
		/// </summary>
		/// <returns>HTTP request body</returns>
		std::string_view getBody() const;

		/// <summary>
		/// Session wrapper
		/// </summary>
		/// <param name="name">attribute name</param>
		/// <param name="value">attribute value</param>
		void setAttribute(std::string_view name, std::string_view value);

		/// <summary>
		/// Session wrapper
		/// </summary>
		/// <param name="name">attribute name</param>
		/// <returns>attribute value</returns>
		/// <exception cref="std::out_of_range"></exception>
		std::string getAttribute(std::string_view name);

		/// <summary>
		/// Session wrapper
		/// </summary>
		void deleteSession();

		/// <summary>
		/// Session wrapper
		/// </summary>
		/// <param name="name"></param>
		void removeAttribute(std::string_view name);

		std::optional<JsonObject> getTokenPayload() const;

		std::optional<std::string_view> getToken() const;

		WebFramework getWebFrameworkInstance() const;

		/// <summary>
		/// Client's cookies
		/// </summary>
		/// <returns>HTTP cookies as map</returns>
		const std::unordered_map<std::string, std::string>& getCookies() const;

		/**
		 * @brief Get data from multipart/form-data
		 * @return
		 */
		const std::vector<Multipart>& getMultiparts() const;

		LargeData getLargeData() const;

		/// <summary>
		/// ResourceExecutor wrapper
		/// </summary>
		/// <param name="filePath">path to asset file from assets folder</param>
		/// <param name="fileName">Optional parameter for specifying name of file in Content-Disposition HTTP header, ASCII name required</param>
		/// <exception cref="framework::exceptions::DynamicPagesSyntaxException"></exception>
		/// <exception cref="std::exception"></exception>
		void sendAssetFile(std::string_view filePath, HttpResponse& response, const JsonObject& arguments = {}, std::string_view fileName = "");

		/**
		* Send non dynamic file
		* @param filePath Path to asset file from assets folder
		* @param fileName Optional parameter for specifying name of file in Content-Disposition HTTP header, ASCII name required
		* @exception std::exception
		*/
		void sendStaticFile(std::string_view filePath, HttpResponse& response, std::string_view fileName = "");

		/**
		* Send .wfdp file
		* @param filePath Path to asset file from assets folder
		* @param fileName Optional parameter for specifying name of file in Content-Disposition HTTP header, ASCII name required
		* @exception framework::exceptions::DynamicPagesSyntaxException
		* @exception std::exception
		*/
		void sendDynamicFile(std::string_view filePath, HttpResponse& response, const JsonObject& arguments, std::string_view fileName = "");

		/**
		* Send large files
		* @param filePath Path to asset file from assets folder
		* @param fileName Name of file in Content-Disposition HTTP header, ASCII name required
		* @param chunkSize Desired size of read data before sending
		*/
		void streamFile(std::string_view filePath, HttpResponse& response, std::string_view fileName, size_t chunkSize = interfaces::IHttpRequest::defaultChunkSize);

		/**
		 * @brief Add new function in .wfdp interpreter
		 * @param functionName Name of new function
		 */
		template<DynamicFunctionImplementation T = DynamicFunction, typename... Args>
		void registerDynamicFunctionClass(std::string_view functionName, Args&&... args);

		/// @brief Remove function from .wfdp interpreter
		/// @param functionName Name of function
		void unregisterDynamicFunction(std::string_view functionName);

		/// @brief Check if function is registered
		/// @param functionName Name of function
		/// @return true if function is registered, false otherwise
		bool isDynamicFunctionRegistered(std::string_view functionName);

		/**
		 * @brief Get file content
		 * @param filePath Path to asset file from assets folder
		 * @return
		 */
		std::string getFile(const std::filesystem::path& filePath) const;

		/**
		 * @brief Process static files like .md
		 * @param fileData Static file content
		 * @param fileExtension Supported processing extension
		 * @return
		 */
		std::string processStaticFile(std::string_view fileData, std::string_view fileExtension);

		/**
		 * @brief Process .wfdp files
		 * @param fileData WFDP file content
		 * @param variables
		 * @return
		 */
		std::string processDynamicFile(std::string_view fileData, const JsonObject& arguments);

		/**
		 * @brief Internal use
		 */
		void setExceptionData(std::string_view errorMessage, ResponseCodes responseCode, std::string_view logCategory = "");

		/**
		 * @brief Set current request state
		 * @param state framework::RequestState values
		 */
		void setRequestState(RequestState state);

		/// <summary>
		/// Getter for JsonParser
		/// </summary>
		/// <returns>JsonParser</returns>
		const JsonParser& getJson() const;

		/**
		 * @brief Get chunks
		 * @return
		 */
		const std::vector<std::string>& getChunks() const;

		std::string_view getRawRequest() const;

		/// <summary>
		/// Get client's address
		/// </summary>
		/// <returns>client's address</returns>
		std::string getClientIpV4() const;

		/// <summary>
		/// Get server's address
		/// </summary>
		/// <returns>server's address</returns>
		std::string getServerIpV4() const;

		/// <summary>
		/// Get client's port
		/// </summary>
		/// <returns>client's port</returns>
		uint16_t getClientPort() const;

		/**
		 * @brief
		 * @param index Port index from config or 0 if port is single value
		 * @return
		 */
		uint16_t getServerPort(size_t index = 0) const;

		uint16_t getCurrentPort() const;

		RequestState getRequestState() const;

		template<DatabaseImplementation T = DefaultDatabase>
		Database getOrCreateDatabase(std::string_view databaseName);

		template<DatabaseImplementation T = DefaultDatabase>
		Database constructDatabase(std::string_view databaseName, std::string_view constructData);

		template<DatabaseImplementation T = DefaultDatabase>
		Database getDatabase(std::string_view databaseName) const;

		/**
		 * @brief
		 * @tparam T
		 * @param databaseName
		 * @param tableName
		 * @param createTableQuery Can be empty for getting existing table
		 * @return
		 */
		template<DatabaseImplementation T = DefaultDatabase>
		Table getOrCreateTable(std::string_view databaseName, std::string_view tableName, std::string_view createTableQuery);

		template<DatabaseImplementation T = DefaultDatabase>
		Table getTable(std::string_view databaseName, std::string_view tableName) const;

		template<RouteParameterType T>
		T getRouteParameter(std::string_view routeParameterName) const;

		/**
		 * @brief Send runtime generated content
		 * @tparam ...Args
		 * @tparam T
		 * @param response
		 * @param ...args
		 */
		template<std::derived_from<utility::ChunkGenerator> T, typename... Args>
		void sendChunks(HttpResponse& response, Args&&... args);

		/**
		 * @brief Send runtime generated content
		 * @param response
		 */
		void sendChunks(HttpResponse& response, utility::ChunkGenerator& generator);

		/**
		 * @brief Send file
		 * @tparam ...Args
		 * @tparam T
		 * @param response
		 * @param fileName
		 * @param ...args
		 */
		template<std::derived_from<utility::ChunkGenerator> T, typename... Args>
		void sendFileChunks(HttpResponse& response, std::string_view fileName, Args&&... args);

		/**
		 * @brief Send file
		 * @param response
		 * @param fileName
		 */
		void sendFileChunks(HttpResponse& response, std::string_view fileName, utility::ChunkGenerator& generator);

		template<MessageBrokerImplementation MessageBrokerT, task_broker::DerivedFromTaskSerializer TaskSerializerT, typename... Args>
		void enqueueTask(Args&&... args);

		template<MessageBrokerImplementation MessageBrokerT, task_broker::DerivedFromTaskSerializer TaskSerializerT>
		void enqueueTask(const TaskSerializerT& serializer);

		template<std::derived_from<exceptions::WebFrameworkAPIException> T = exceptions::WebFrameworkAPIException, typename... Args>
		void throwException(Args&&... args);

		~HttpRequest();

		friend class ExecutorsManager;
	};

	template<RouteParameterType T>
	T HttpRequest::getRouteParameter(std::string_view routeParameterName) const
	{
		if constexpr (std::is_same_v<T, std::string>)
		{
			std::string result(implementation->getRouteStringParameter(routeParameterName.data()));

			return result;
		}
		else if constexpr (std::is_integral_v<T>)
		{
			return static_cast<T>(implementation->getRouteIntegerParameter(routeParameterName.data()));
		}
		else if constexpr (std::is_floating_point_v<T>)
		{
			return static_cast<T>(implementation->getRouteDoubleParameter(routeParameterName.data()));
		}
		else
		{
			throw std::runtime_error(std::format("Wrong route parameter type: {}", typeid(T).name()));

			return T();
		}
	}

	template<std::derived_from<utility::ChunkGenerator> T, typename... Args>
	inline void HttpRequest::sendChunks(HttpResponse& response, Args&&... args)
	{
		this->sendFileChunks<T>(response, "", std::forward<Args>(args)...);
	}

	inline void HttpRequest::sendChunks(HttpResponse& response, utility::ChunkGenerator& generator)
	{
		this->sendFileChunks(response, "", generator);
	}

	template<std::derived_from<utility::ChunkGenerator> T, typename... Args>
	inline void HttpRequest::sendFileChunks(HttpResponse& response, std::string_view fileName, Args&&... args)
	{
		T generator(std::forward<Args>(args)...);

		implementation->sendFileChunks(response.implementation, fileName.data(), &generator, [](void* chunkGenerator, size_t* size) -> const char* { return static_cast<T*>(chunkGenerator)->generate(*size).data(); });
	}

	inline void HttpRequest::sendFileChunks(HttpResponse& response, std::string_view fileName, utility::ChunkGenerator& generator)
	{
		implementation->sendFileChunks(response.implementation, fileName.data(), &generator, [](void* chunkGenerator, size_t* size) -> const char* { return static_cast<utility::ChunkGenerator*>(chunkGenerator)->generate(*size).data(); });
	}

	template<MessageBrokerImplementation MessageBrokerT, task_broker::DerivedFromTaskSerializer TaskSerializerT, typename... Args>
	inline void HttpRequest::enqueueTask(Args&&... args)
	{
		TaskSerializerT serializer(std::forward<Args>(args)...);

		this->enqueueTask<MessageBrokerT>(serializer);
	}

	template<MessageBrokerImplementation MessageBrokerT, task_broker::DerivedFromTaskSerializer TaskSerializerT>
	inline void HttpRequest::enqueueTask(const TaskSerializerT& serializer)
	{
		JsonObject data = serializer.serialize();

		data.weak = true;

		implementation->enqueueTask(MessageBrokerT::taskBrokerName.data(), data.implementation);
	}

	template<std::derived_from<exceptions::WebFrameworkAPIException> T, typename... Args>
	inline void HttpRequest::throwException(Args&&... args)
	{
		T exception(std::forward<Args>(args)...);

		this->setExceptionData(exception.what(), exception.getResponseCode(), exception.getLogCategory());

		implementation->throwException(exception.what(), static_cast<int64_t>(exception.getResponseCode()), exception.getLogCategory().data(), typeid(T).hash_code());
	}
}

namespace framework
{
	inline size_t HttpRequest::InsensitiveStringHash::operator() (const std::string& value) const
	{
		std::string temp;

		temp.reserve(value.size());

		std::transform
		(
			value.begin(),
			value.end(),
			std::back_inserter(temp),
			[](char c) -> char
			{
				return std::tolower(c);
			}
		);

		return std::hash<std::string>()(temp);
	}

	inline bool HttpRequest::InsensitiveStringEqual::operator () (const std::string& left, const std::string& right) const
	{
		return std::equal
		(
			left.begin(), left.end(),
			right.begin(), right.end(),
			[](char first, char second) { return std::tolower(first) == std::tolower(second); }
		);
	}

	inline Multipart::Multipart(const char* name, const char* fileName, const char* contentType, std::string_view data) :
		name(name),
		data(data)
	{
		if (fileName)
		{
			this->fileName = fileName;
		}

		if (contentType)
		{
			this->contentType = contentType;
		}
	}

	inline const std::string& Multipart::getName() const
	{
		return name;
	}

	inline const std::optional<std::string>& Multipart::getFileName() const
	{
		return fileName;
	}

	inline const std::optional<std::string>& Multipart::getContentType() const
	{
		return contentType;
	}

	inline const std::string& Multipart::getData() const
	{
		return data;
	}

	inline LargeData::LargeData(std::string_view dataPart, bool isLastPacket) :
		dataPart(dataPart),
		isLastPacket(isLastPacket)
	{

	}

	inline void HttpRequest::initHeaders()
	{
		auto initHeadersBuffer = [](size_t size, void* buffer)
			{
				reinterpret_cast<HttpRequest::HeadersMap*>(buffer)->reserve(size);
			};
		auto addHeader = [](const char* key, const char* value, size_t index, void* buffer)
			{
				reinterpret_cast<HttpRequest::HeadersMap*>(buffer)->try_emplace(key, value);
			};

		implementation->getHeaders(initHeadersBuffer, addHeader, &headers);
	}

	inline void HttpRequest::initQueryParameters()
	{
		auto initQueryBuffer = [](size_t size, void* buffer)
			{
				reinterpret_cast<std::unordered_map<std::string, std::string>*>(buffer)->reserve(size);
			};
		auto addQueryParameter = [](const char* key, const char* value, size_t index, void* buffer)
			{
				reinterpret_cast<std::unordered_map<std::string, std::string>*>(buffer)->try_emplace(key, value);
			};

		implementation->getQueryParameters(initQueryBuffer, addQueryParameter, &queryParameters);
	}

	inline void HttpRequest::initCookies()
	{
		auto initCookiesBuffer = [](size_t size, void* buffer)
			{
				reinterpret_cast<std::unordered_map<std::string, std::string>*>(buffer)->reserve(size);
			};
		auto addCookie = [](const char* key, const char* value, size_t index, void* buffer)
			{
				reinterpret_cast<std::unordered_map<std::string, std::string>*>(buffer)->try_emplace(key, value);
			};

		implementation->getCookies(initCookiesBuffer, addCookie, &cookies);
	}

	inline void HttpRequest::initMultiparts()
	{
		auto initMultipartsBuffer = [](size_t size, void* buffer)
			{
				static_cast<std::vector<Multipart>*>(buffer)->reserve(size);
			};
		auto addMultipart = [](const char* name, const char* fileName, const char* contentType, const char* data, size_t dataSize, size_t index, void* buffer)
			{
				static_cast<std::vector<Multipart>*>(buffer)->emplace_back(name, fileName, contentType, std::string(data, dataSize));
			};

		implementation->getMultiparts(initMultipartsBuffer, addMultipart, &multiparts);
	}

	inline void HttpRequest::initChunks()
	{
		auto addChunk = [](const char* chunk, size_t chunkSize, size_t index, void* buffer)
			{
				reinterpret_cast<std::vector<std::string>*>(buffer)->emplace_back(chunk, chunkSize);
			};
		auto initChunkBuffer = [](size_t size, void* buffer)
			{
				reinterpret_cast<std::vector<std::string>*>(buffer)->reserve(size);
			};

		implementation->getChunks(initChunkBuffer, addChunk, &chunks);
	}

	template<std::derived_from<exceptions::WebFrameworkAPIException> T>
	inline bool HttpRequest::isException(const std::exception& exception)
	{
		using checkExceptionHash = bool (*)(const void* exception, size_t hash);

		return utility::DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(checkExceptionHash, &exception, typeid(T).hash_code());
	}

	inline interfaces::IHttpRequest* HttpRequest::getImplementation() const
	{
		return implementation;
	}

	inline HttpRequest::HttpRequest(interfaces::IHttpRequest* implementation) :
		implementation(implementation),
		json(implementation->getJson())
	{
		this->initHeaders();
		this->initQueryParameters();
		this->initMultiparts();
		this->initChunks();
	}

	inline HttpRequest::HttpRequest(HttpRequest&& other) noexcept
	{
		(*this) = std::move(other);
	}

	inline HttpRequest& HttpRequest::operator =(HttpRequest&& other) noexcept
	{
		implementation = other.implementation;
		json = std::move(other.json);
		headers = std::move(other.headers);
		queryParameters = std::move(other.queryParameters);
		cookies = std::move(other.cookies);
		multiparts = std::move(other.multiparts);
		chunks = std::move(other.chunks);

		other.implementation = nullptr;

		return *this;
	}

	inline std::string_view HttpRequest::getRawParameters() const
	{
		return implementation->getRawParameters();
	}

	inline std::string_view HttpRequest::getMethod() const
	{
		return implementation->getMethod();
	}

	inline const std::unordered_map<std::string, std::string>& HttpRequest::getQueryParameters() const
	{
		return queryParameters;
	}

	inline std::string HttpRequest::getHTTPVersion() const
	{
		return std::format("HTTP/{}", implementation->getHTTPVersion());
	}

	inline const HttpRequest::HeadersMap& HttpRequest::getHeaders() const
	{
		return headers;
	}

	inline std::string_view HttpRequest::getBody() const
	{
		size_t bodySize = 0;
		const char* result = implementation->getBody(&bodySize);

		return std::string_view(result, bodySize);
	}

	inline void HttpRequest::setAttribute(std::string_view name, std::string_view value)
	{
		implementation->setAttribute(name.data(), value.data());
	}

	inline std::string HttpRequest::getAttribute(std::string_view name)
	{
		const char* temp = implementation->getAttribute(name.data());
		std::string result(temp);

		implementation->deleteAttribute(temp);

		return result;
	}

	inline void HttpRequest::deleteSession()
	{
		implementation->deleteSession();
	}

	inline void HttpRequest::removeAttribute(std::string_view name)
	{
		implementation->removeAttribute(name.data());
	}

	inline std::optional<JsonObject> HttpRequest::getTokenPayload() const
	{
		if (void* result = implementation->getTokenPayload())
		{
			return JsonObject(result, false);
		}

		return std::nullopt;
	}

	inline std::optional<std::string_view> HttpRequest::getToken() const
	{
		if (const char* result = implementation->getToken())
		{
			return std::string_view(result);
		}

		return std::nullopt;
	}

	inline WebFramework HttpRequest::getWebFrameworkInstance() const
	{
		return WebFramework(implementation->getWebFrameworkInstance());
	}

	inline const std::unordered_map<std::string, std::string>& HttpRequest::getCookies() const
	{
		return cookies;
	}

	inline const std::vector<Multipart>& HttpRequest::getMultiparts() const
	{
		return multiparts;
	}

	inline LargeData HttpRequest::getLargeData() const
	{
		const interfaces::CLargeData* data = implementation->getLargeData();

		return LargeData(std::string_view(data->dataPart, data->dataPartSize), data->isLastPacket);
	}

	inline void HttpRequest::sendAssetFile(std::string_view filePath, HttpResponse& response, const JsonObject& arguments, std::string_view fileName)
	{
		implementation->sendAssetFile(filePath.data(), response.implementation, arguments.implementation, fileName.data());
	}

	inline void HttpRequest::sendStaticFile(std::string_view filePath, HttpResponse& response, std::string_view fileName)
	{
		implementation->sendStaticFile(filePath.data(), response.implementation, fileName.data());
	}

	inline void HttpRequest::sendDynamicFile(std::string_view filePath, HttpResponse& response, const JsonObject& arguments, std::string_view fileName)
	{
		implementation->sendDynamicFile(filePath.data(), response.implementation, arguments.implementation, fileName.data());
	}

	inline void HttpRequest::streamFile(std::string_view filePath, HttpResponse& response, std::string_view fileName, size_t chunkSize)
	{
		implementation->streamFile(filePath.data(), response.implementation, fileName.data(), chunkSize);
	}

	template<DynamicFunctionImplementation T, typename... Args>
	inline void HttpRequest::registerDynamicFunctionClass(std::string_view functionName, Args&&... args)
	{
		if constexpr (std::derived_from<T, DynamicFunction> && T::dynamicFunctionImplementationName == DynamicFunction::dynamicFunctionImplementationName)
		{
			T* dynamicFunction = new T(std::forward<Args>(args)...);
			struct
			{
				void* dynamicFunction;
				void (*callFunction)(void* dynamicFunction, const std::span<std::string_view>& arguments, void* data, void(*callback)(const char* result, size_t size, void* data));
				void (*deleter)(void* implementation);
			} dynamicFunctionController;

			dynamicFunctionController.dynamicFunction = dynamicFunction;
			dynamicFunctionController.callFunction = &DynamicFunction::call;
			dynamicFunctionController.deleter = &DynamicFunction::deleter;

			implementation->registerDynamicFunctionClass(functionName.data(), T::dynamicFunctionImplementationName.data(), static_cast<void*>(&dynamicFunctionController));
		}
		else if constexpr (T::dynamicFunctionImplementationName == "python")
		{
			static_assert(sizeof...(Args) == 1);

			implementation->registerDynamicFunctionClass(functionName.data(), T::dynamicFunctionImplementationName.data(), args...);
		}
		else
		{
			this->throwException(std::format("Can't register dynamic function class with name: {}", functionName), ResponseCodes::internalServerError);
		}
	}

	inline void HttpRequest::unregisterDynamicFunction(std::string_view functionName)
	{
		implementation->unregisterDynamicFunction(functionName.data());
	}

	inline bool HttpRequest::isDynamicFunctionRegistered(std::string_view functionName)
	{
		return implementation->isDynamicFunctionRegistered(functionName.data());
	}

	inline std::string HttpRequest::getFile(const std::filesystem::path& filePath) const
	{
		std::string result;
		auto fillBuffer = [](const char* data, size_t size, void* buffer)
			{
				static_cast<std::string*>(buffer)->append(data, size);
			};

		implementation->getFile(filePath.string().data(), fillBuffer, &result);

		return result;
	}

	inline std::string HttpRequest::processStaticFile(std::string_view fileData, std::string_view fileExtension)
	{
		std::string result;
		auto fillBuffer = [](const char* data, size_t size, void* buffer)
			{
				static_cast<std::string*>(buffer)->append(data, size);
			};

		implementation->processStaticFile(fileData.data(), fileData.size(), fileExtension.data(), fillBuffer, &result);

		return result;
	}

	inline std::string HttpRequest::processDynamicFile(std::string_view fileData, const JsonObject& arguments)
	{
		std::string result;
		auto fillBuffer = [](const char* data, size_t size, void* buffer)
			{
				static_cast<std::string*>(buffer)->append(data, size);
			};

		implementation->processDynamicFile(fileData.data(), fileData.size(), arguments.implementation, fillBuffer, &result);

		return result;
	}

	inline void HttpRequest::setExceptionData(std::string_view errorMessage, ResponseCodes responseCode, std::string_view logCategory)
	{
		implementation->setExceptionData(errorMessage.data(), static_cast<int>(responseCode), logCategory.data());
	}

	inline void HttpRequest::setRequestState(RequestState state)
	{
		implementation->setRequestState(static_cast<interfaces::RequestState>(state));
	}

	inline const JsonParser& HttpRequest::getJson() const
	{
		return json;
	}

	inline const std::vector<std::string>& HttpRequest::getChunks() const
	{
		return chunks;
	}

	inline std::string_view HttpRequest::getRawRequest() const
	{
		return implementation->getRawRequest();
	}

	inline std::string HttpRequest::getClientIpV4() const
	{
		const char* temp = implementation->getClientIpV4();
		std::string result(temp);

		implementation->deleteClientIpV4(temp);

		return result;
	}

	inline std::string HttpRequest::getServerIpV4() const
	{
		const char* temp = implementation->getServerIpV4();
		std::string result(temp);

		implementation->deleteServerIpV4(temp);

		return result;
	}

	inline uint16_t HttpRequest::getClientPort() const
	{
		return implementation->getClientPort();
	}

	inline uint16_t HttpRequest::getServerPort(size_t index) const
	{
		return implementation->getServerPort(index);
	}

	inline uint16_t HttpRequest::getCurrentPort() const
	{
		return implementation->getCurrentPort();
	}

	inline RequestState HttpRequest::getRequestState() const
	{
		return static_cast<RequestState>(implementation->getRequestState());
	}

	template<DatabaseImplementation T>
	inline Database HttpRequest::getOrCreateDatabase(std::string_view databaseName)
	{
		return Database(implementation->getOrCreateDatabase(databaseName.data(), T::databaseImplementationName.data()));
	}

	template<DatabaseImplementation T>
	inline Database HttpRequest::constructDatabase(std::string_view databaseName, std::string_view constructData)
	{
		return Database(implementation->constructDatabase(databaseName.data(), constructData.data(), T::databaseImplementationName.data()));
	}

	template<DatabaseImplementation T>
	inline Database HttpRequest::getDatabase(std::string_view databaseName) const
	{
		return Database(implementation->getDatabase(databaseName.data(), T::databaseImplementationName.data()));
	}

	template<DatabaseImplementation T>
	inline Table HttpRequest::getOrCreateTable(std::string_view databaseName, std::string_view tableName, std::string_view createTableQuery)
	{
		return this->getOrCreateDatabase<T>(databaseName).getOrCreateTable(tableName, createTableQuery);
	}

	template<DatabaseImplementation T>
	inline Table HttpRequest::getTable(std::string_view databaseName, std::string_view tableName) const
	{
		return this->getDatabase<T>(databaseName).getTable(tableName);
	}

	inline HttpRequest::~HttpRequest()
	{
		implementation = nullptr;
	}
}
