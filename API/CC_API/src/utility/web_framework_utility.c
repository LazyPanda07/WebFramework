#include "utility/web_framework_utility.h"

web_framework_exception_t wf_generate_uuid(web_framework_string_t* result)
{
	web_framework_exception_t exception = NULL;

	typedef void* (*generateWebFrameworkUUID)(void** exception);

	*result = CALL_WEB_FRAMEWORK_FUNCTION(generateWebFrameworkUUID, &exception);

	return exception;
}

web_framework_exception_t wf_generate_sha256(const char* data, size_t size, web_framework_string_t* result)
{
	web_framework_exception_t exception = NULL;

	typedef void* (*generateSha256)(const char* data, size_t size, void** exception);

	*result = CALL_WEB_FRAMEWORK_FUNCTION(generateSha256, data, size, &exception);

	return exception;
}

web_framework_exception_t wf_generate_binary_asset_file(const char* directory_path, const char* output_path, void(*progress_callback)(float progress, const char* asset_path, void* data), void* data, const char* prefix_path)
{
	web_framework_exception_t exception = NULL;

	typedef void (*generateBinaryAssetFile)(const char* directoryPath, const char* prefixPath, const char* outputPath, void(*progressCallback)(float progress, const char* assetPath, void* data), void* data, void** exception);

	CALL_WEB_FRAMEWORK_FUNCTION(generateBinaryAssetFile, directory_path, prefix_path, output_path, progress_callback, data, &exception);

	return exception;
}

web_framework_exception_t wf_create_jwt_with_string(json_object_t* data, int64_t expiration_time_in_minutes, const char* jwt_secret_variable_name, web_framework_string_t* result)
{
	web_framework_exception_t exception = NULL;

	typedef void* (*createJwtWithString)(void* jsonData, int64_t expirationTimeInMinutes, const char* jwtSecretVariableName, void** exception);

	*result = CALL_WEB_FRAMEWORK_FUNCTION(createJwtWithString, data->implementation, expiration_time_in_minutes, jwt_secret_variable_name ? jwt_secret_variable_name : "JWT_SECRET", &exception);

	return exception;
}

web_framework_exception_t wf_create_jwt_with_context(json_object_t* data, int64_t expiration_time_in_minutes, web_framework_t framework_instance, web_framework_string_t* result)
{
	web_framework_exception_t exception = NULL;

	typedef void* (*createJwtWithContext)(void* jsonData, int64_t expirationTimeInMinutes, void* frameworkInstance, void** exception);

	*result = CALL_WEB_FRAMEWORK_FUNCTION(createJwtWithContext, data->implementation, expiration_time_in_minutes, framework_instance.implementation, &exception);

	return exception;
}

web_framework_exception_t wf_get_supported_features(web_framework_string_t* result)
{
	web_framework_exception_t exception = NULL;

	typedef void* (*getSupportedFeatures)(void** exception);

	*result = CALL_WEB_FRAMEWORK_FUNCTION(getSupportedFeatures, &exception);

	return exception;
}

web_framework_exception_t wf_log_verbose(const char* message, const char* category, bool* result)
{
	web_framework_exception_t exception = NULL;

	typedef bool (*logVerbose)(const char* message, const char* category, void** exception);

	bool temp = CALL_WEB_FRAMEWORK_FUNCTION(logVerbose, message, category, &exception);

	if (result)
	{
		*result = temp;
	}

	return exception;
}

web_framework_exception_t wf_log_info(const char* message, const char* category, bool* result)
{
	web_framework_exception_t exception = NULL;

	typedef bool (*logInfo)(const char* message, const char* category, void** exception);

	bool temp = CALL_WEB_FRAMEWORK_FUNCTION(logInfo, message, category, &exception);

	if (result)
	{
		*result = temp;
	}

	return exception;
}

web_framework_exception_t wf_log_warning(const char* message, const char* category, bool* result)
{
	web_framework_exception_t exception = NULL;

	typedef bool (*logWarning)(const char* message, const char* category, void** exception);

	bool temp = CALL_WEB_FRAMEWORK_FUNCTION(logWarning, message, category, &exception);

	if (result)
	{
		*result = temp;
	}

	return exception;
}

web_framework_exception_t wf_log_error(const char* message, const char* category, bool* result)
{
	web_framework_exception_t exception = NULL;

	typedef bool (*logError)(const char* message, const char* category, void** exception);

	bool temp = CALL_WEB_FRAMEWORK_FUNCTION(logError, message, category, &exception);

	if (result)
	{
		*result = temp;
	}

	return exception;
}

web_framework_exception_t wf_log_fatal_error(const char* message, const char* category, int32_t exit_code, bool* result)
{
	web_framework_exception_t exception = NULL;

	typedef bool (*logFatalError)(const char* message, const char* category, int32_t exitCode, void** exception);

	bool temp = CALL_WEB_FRAMEWORK_FUNCTION(logFatalError, message, category, exit_code, &exception);

	if (result)
	{
		*result = temp;
	}

	return exception;
}

web_framework_exception_t wf_set_log_verbosity(web_framework_log_verbosity_t verbosity, bool* result)
{
	web_framework_exception_t exception = NULL;

	typedef bool (*setLogVerbosity)(int32_t verbosity, void** exception);

	bool temp = CALL_WEB_FRAMEWORK_FUNCTION(setLogVerbosity, verbosity, &exception);

	if (result)
	{
		*result = temp;
	}

	return exception;
}
