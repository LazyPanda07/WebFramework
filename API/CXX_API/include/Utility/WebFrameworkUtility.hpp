#pragma once

#include <chrono>
#include <format>
#include <string_view>

#include "DLLHandler.hpp"
#include "Exceptions/WebFrameworkException.hpp"
#include "Databases/SqlValue.hpp"
#include "JsonObject.hpp"
#include "WebFramework.hpp"

namespace framework::utility::log
{
	/**
	* @brief WebFramework logging verbosity
	*/
	enum class WebFrameworkVerbosity
	{
		verbose,
		info,
		warning,
		error
	};
}

namespace framework::utility
{
	namespace uuid
	{
		/**
		 * @brief Generate UUID in format xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx
		 * @return
		 */
		std::string generateUuid();
	}

	namespace encoding
	{
		/**
		 * @brief Generate SHA256 hash
		 * @param data Data
		 * @return
		 */
		std::string generateSha256(std::string_view data);
	}

	namespace database
	{
		/**
		 * @brief Helper function for SqlValue
		 * @tparam ...Args
		 * @param ...args
		 * @return
		 */
		template<typename... Args>
		std::array<SqlValue, sizeof...(Args)> makeSqlValues(Args&&... args);
	}

	namespace token
	{
		std::string createJwt(const JsonObject& data, std::chrono::minutes expirationTime, std::string_view jwtSecretVariableName = "JWT_SECRET");

		std::string createJwt(const JsonObject& data, std::chrono::minutes expirationTime, const WebFramework& frameworkInstance);
	}

	namespace log
	{
		/**
		 * @brief Log verbose information
		 * @param format Log formatted message that will be used in std::format if ...args is present
		 * @param category Log category
		 * @param ...args std::format arguments
		 * @return true if logging is available
		 */
		template<typename... Args>
		bool verbose(std::string_view format, std::string_view category, Args&&... args);

		/**
		 * @brief Log some information
		 * @param format Log formatted message that will be used in std::format if ...args is present
		 * @param category Log category
		 * @param ...args std::format arguments
		 * @return true if logging is available
		 */
		template<typename... Args>
		bool info(std::string_view format, std::string_view category, Args&&... args);

		/**
		 * @brief Log warning
		 * @param format Log formatted message that will be used in std::format if ...args is present
		 * @param category Log category
		 * @param ...args std::format arguments
		 * @return true if logging is available
		 */
		template<typename... Args>
		bool warning(std::string_view format, std::string_view category, Args&&... args);

		/**
		 * @brief Log error
		 * @param format Log formatted message that will be used in std::format if ...args is present
		 * @param category Log category
		 * @param ...args std::format arguments
		 * @return true if logging is available
		 */
		template<typename... Args>
		bool error(std::string_view format, std::string_view category, Args&&... args);

		/**
		 * @brief Log fatal error and exit program with exit code
		 * @param format Log formatted message that will be used in std::format if ...args is present
		 * @param category Log category
		 * @param exitCode Program exit code
		 * @param ...args std::format arguments
		 * @return true if logging is available
		 */
		template<typename... Args>
		bool fatalError(std::string_view format, std::string_view category, int32_t exitCode, Args&&... args);

		/**
		* @brief Set WebFramework logging verbosity
		* @param verbosity Log verbosity
		* @return true if logging is available
		*/
		bool setVerbosity(WebFrameworkVerbosity verbosity);
	}

	/**
	 * @brief Generates a binary asset file from the specified input file and writes it to the given output path. Progress may be reported via an optional callback.
	 * @param directoryPath Path to the input directory with assets to convert into a binary asset.
	 * @param outputPath Path where the generated binary asset file will be written.
	 * @param progressCallback Optional callback invoked to report progress. The callback has the signature void(float progress, const char* assetPath, void* data); progress is typically in the range [0.0, 1.0], assetPath is a null-terminated string identifying the currently processed asset, and data is the user pointer provided to this function.
	 * @param data Optional user-defined pointer that is passed through to progressCallback; defaults to nullptr.
	 * @param prefixPath Optional Prefix path relative to assets directory
	 */
	void generateBinaryAssetFile(const std::filesystem::path& directoryPath, const std::filesystem::path& outputPath, void(*progressCallback)(float progress, const char* assetPath, void* data) = nullptr, void* data = nullptr, const std::string& prefixPath = "");

	/**
	 * @brief Get list of all supported optional features
	 * @return
	 */
	std::string getSupportedFeatures();
}

namespace framework::utility
{
	namespace uuid
	{
		inline std::string generateUuid()
		{
			using generateWebFrameworkUUID = void* (*)(void** exception);
			void* exception = nullptr;
			DllHandler& instance = DllHandler::getInstance();

			void* result = instance.CALL_WEB_FRAMEWORK_FUNCTION(generateWebFrameworkUUID, &exception);

			if (exception)
			{
				throw exceptions::WebFrameworkException(exception);
			}

			return instance.getString(result);
		}
	}

	namespace encoding
	{
		inline std::string generateSha256(std::string_view data)
		{
			using generateSha256 = void* (*)(const char* data, size_t size, void** exception);
			void* exception = nullptr;
			DllHandler& instance = DllHandler::getInstance();

			void* result = instance.CALL_WEB_FRAMEWORK_FUNCTION(generateSha256, data.data(), data.size(), &exception);

			if (exception)
			{
				throw exceptions::WebFrameworkException(exception);
			}

			return instance.getString(result);
		}
	}

	namespace database
	{
		template<typename... Args>
		inline std::array<SqlValue, sizeof...(Args)> makeSqlValues(Args&&... args)
		{
			std::array<SqlValue, sizeof...(Args)> result({ std::forward<Args>(args)... });

			return result;
		}
	}

	namespace token
	{
		inline std::string createJwt(const JsonObject& data, std::chrono::minutes expirationTime, std::string_view jwtSecretVariableName)
		{
			using createJwtWithString = void* (*) (void* data, int64_t expirationTimeInMinutes, const char* jwtSecretVariableName, void** exception);
			void* exception = nullptr;
			DllHandler& instance = DllHandler::getInstance();

			void* result = instance.CALL_WEB_FRAMEWORK_FUNCTION(createJwtWithString, data.implementation, expirationTime.count(), jwtSecretVariableName.data(), &exception);

			if (exception)
			{
				throw exceptions::WebFrameworkException(exception);
			}

			return instance.getString(result);
		}

		inline std::string createJwt(const JsonObject& data, std::chrono::minutes expirationTime, const WebFramework& frameworkInstance)
		{
			using createJwtWithContext = void* (*) (void* data, int64_t expirationTimeInMinutes, void* frameworkInstance, void** exception);
			void* exception = nullptr;
			DllHandler& instance = DllHandler::getInstance();

			void* result = instance.CALL_WEB_FRAMEWORK_FUNCTION(createJwtWithContext, data.implementation, expirationTime.count(), frameworkInstance.implementation, &exception);

			if (exception)
			{
				throw exceptions::WebFrameworkException(exception);
			}

			return instance.getString(result);
		}
	}

	namespace log
	{
		template<typename... Args>
		inline bool verbose(std::string_view format, std::string_view category, Args&&... args)
		{
			using logVerbose = bool(*)(const char* message, const char* category, void** exception);
			void* exception = nullptr;

			bool result = false;

			if constexpr (sizeof...(args))
			{
				result = DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(logVerbose, std::vformat(format, std::make_format_args(args...)).data(), category.data(), &exception);
			}
			else
			{
				result = DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(logVerbose, format.data(), category.data(), &exception);
			}

			if (exception)
			{
				throw exceptions::WebFrameworkException(exception);
			}

			return result;
		}

		template<typename... Args>
		inline bool info(std::string_view format, std::string_view category, Args&&... args)
		{
			using logInfo = bool(*)(const char* message, const char* category, void** exception);
			void* exception = nullptr;

			bool result = false;

			if constexpr (sizeof...(args))
			{
				result = DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(logInfo, std::vformat(format, std::make_format_args(args...)).data(), category.data(), &exception);
			}
			else
			{
				result = DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(logInfo, format.data(), category.data(), &exception);
			}

			if (exception)
			{
				throw exceptions::WebFrameworkException(exception);
			}

			return result;
		}

		template<typename... Args>
		inline bool warning(std::string_view format, std::string_view category, Args&&... args)
		{
			using logWarning = bool(*)(const char* message, const char* category, void** exception);
			void* exception = nullptr;

			bool result = false;

			if constexpr (sizeof...(args))
			{
				result = DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(logWarning, std::vformat(format, std::make_format_args(args...)).data(), category.data(), & exception);
			}
			else
			{
				result = DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(logWarning, format.data(), category.data(), &exception);
			}

			if (exception)
			{
				throw exceptions::WebFrameworkException(exception);
			}

			return result;
		}

		template<typename... Args>
		inline bool error(std::string_view format, std::string_view category, Args&&... args)
		{
			using logError = bool(*)(const char* message, const char* category, void** exception);
			void* exception = nullptr;

			bool result = false;

			if constexpr (sizeof...(args))
			{
				result = DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(logError, std::vformat(format, std::make_format_args(args...)).data(), category.data(), & exception);
			}
			else
			{
				result = DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(logError, format.data(), category.data(), &exception);
			}

			if (exception)
			{
				throw exceptions::WebFrameworkException(exception);
			}

			return result;
		}

		template<typename... Args>
		inline bool fatalError(std::string_view format, std::string_view category, int32_t exitCode, Args&&... args)
		{
			using logFatalError = bool(*)(const char* message, const char* category, int32_t exitCode, void** exception);
			void* exception = nullptr;

			bool result = false;

			if constexpr (sizeof...(args))
			{
				result = DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(logFatalError, std::vformat(format, std::make_format_args(args...)).data(), category.data(), exitCode, & exception);
			}
			else
			{
				result = DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(logFatalError, format.data(), category.data(), exitCode, &exception);
			}

			if (exception)
			{
				throw exceptions::WebFrameworkException(exception);
			}

			return result;
		}

		inline bool setVerbosity(WebFrameworkVerbosity verbosity)
		{
			using setLogVerbosity = bool(*)(int32_t verbosity, void** exception);
			void* exception = nullptr;

			bool result = DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(setLogVerbosity, static_cast<int32_t>(verbosity), &exception);

			if (exception)
			{
				throw exceptions::WebFrameworkException(exception);
			}

			return result;
		}
	}

	inline void generateBinaryAssetFile(const std::filesystem::path& directoryPath, const std::filesystem::path& outputPath, void(*progressCallback)(float progress, const char* assetPath, void* data), void* data, const std::string& prefixPath)
	{
		using generateBinaryAssetFile = void (*)(const char* filePath, const char* prefixPath, const char* outputPath, void(*progressCallback)(float progress, const char* assetPath, void* data), void* data, void** exception);
		void* exception = nullptr;

		if (!std::filesystem::exists(directoryPath))
		{
			throw std::runtime_error(std::format("Can't find {} path", directoryPath.string()));
		}

		if (!std::filesystem::is_directory(directoryPath))
		{
			throw std::runtime_error(std::format("{} must be directory", directoryPath.string()));
		}

		DllHandler::getInstance().CALL_WEB_FRAMEWORK_FUNCTION(generateBinaryAssetFile, directoryPath.string().data(), prefixPath.size() ? prefixPath.data() : nullptr, outputPath.string().data(), progressCallback, data, &exception);

		if (exception)
		{
			throw exceptions::WebFrameworkException(exception);
		}
	}

	inline std::string getSupportedFeatures()
	{
		using getSupportedFeatures = void* (*)(void** exception);
		void* exception = nullptr;
		DllHandler& instance = DllHandler::getInstance();

		void* result = instance.CALL_WEB_FRAMEWORK_FUNCTION(getSupportedFeatures, &exception);

		if (exception)
		{
			throw exceptions::WebFrameworkException(exception);
		}

		return instance.getString(result);
	}
}
