#pragma once

#include "../dll_handler.h"
#include "../json_object.h"

#define DEFAULT_CHUNK_SIZE 14680064

/**
 * @brief WebFramework logging verbosity
 */
typedef enum web_framework_log_verbosity
{
	VERBOSE_VERBOSITY,
	INFO_VERBOSITY,
	WARNING_VERBOSITY,
	ERROR_VERBOSITY
} web_framework_log_verbosity_t;

/**
 * @brief Generate UUID in format xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx
 * @param result UUID. Delete with wf_delete_string function
 * @return Error if occurred
 */
web_framework_exception_t wf_generate_uuid(web_framework_string_t* result);

/**
 * @brief Generate SHA256 hash
 * @param data Data
 * @param size data size
 * @param result 
 * @return Error if occurred
 */
web_framework_exception_t wf_generate_sha256(const char* data, size_t size, web_framework_string_t* result);

/**
 * @brief Generates a binary asset file by packaging assets from a directory into the specified output file.
 * @param directory_path Path to the directory containing the assets to be packaged. Must be a valid, null-terminated C string.
 * @param output_path Path to the output binary asset file to create. Must be a valid, null-terminated C string.
 * @param progress_callback Optional callback invoked to report progress. The callback receives a float progress value (typically 0.0 to 1.0), the path of the asset currently being processed, and the user-provided data pointer. May be NULL if progress reporting is not needed.
 * @param data Opaque user pointer passed through to the progress_callback each time it is invoked.
 * @param prefixPath Optional Prefix path relative to assets directory
 * @return Error if occurred
 */
web_framework_exception_t wf_generate_binary_asset_file(const char* directory_path, const char* output_path, void(*progress_callback)(float progress, const char* asset_path, void* data), void* data, const char* prefix_path);

/**
 * @brief Creates a JSON Web Token (JWT) from the given JSON payload and expiration time.
 * @param data Pointer to a JSON object containing the claims/payload to include in the token. Must not be NULL.
 * @param expiration_time_in_minutes Expiration time for the token, in minutes from the current time.
 * @param jwt_secret_variable_name Variable with secret for signing JWT. If NULL default variable name used(JWT_SECRET)
 * @param result Output pointer to a web_framework_string_t that will receive the generated JWT string. Must point to a valid web_framework_string_t. Delete with wf_delete_string function
 * @return Error if occurred
 */
web_framework_exception_t wf_create_jwt_with_string(json_object_t* data, int64_t expiration_time_in_minutes, const char* jwt_secret_variable_name, web_framework_string_t* result);

/**
 * @brief Creates a JSON Web Token (JWT) from the given JSON payload and expiration time.
 * @param data Pointer to a JSON object containing the claims/payload to include in the token. Must not be NULL.
 * @param expiration_time_in_minutes Expiration time for the token, in minutes from the current time.
 * @param framework_instance web_framework_t instance
 * @param result Output pointer to a web_framework_string_t that will receive the generated JWT string. Must point to a valid web_framework_string_t. Delete with wf_delete_string function
 * @return Error if occurred
 */
web_framework_exception_t wf_create_jwt_with_context(json_object_t* data, int64_t expiration_time_in_minutes, web_framework_t framework_instance, web_framework_string_t* result);

/**
 * @brief Get list of all supported optional features
 * @param result List with supported features. Must point to a valid web_framework_string_t. Delete with wf_delete_string function
 * @return Error if occurred
 */
web_framework_exception_t wf_get_supported_features(web_framework_string_t* result);

/**
 * @brief Log verbose information
 * @param message Log message
 * @param category Log category
 * @param result Optional. true if logging is available
 * @return Error if occurred
 */
web_framework_exception_t wf_log_verbose(const char* message, const char* category, bool* result);

/**
 * @brief Log some information
 * @param message Log message
 * @param category Log category
 * @param result Optional. true if logging is available
 * @return Error if occurred
 */
web_framework_exception_t wf_log_info(const char* message, const char* category, bool* result);

/**
 * @brief Log warning
 * @param message Log message
 * @param category Log category
 * @param result Optional. true if logging is available
 * @return Error if occurred
 */
web_framework_exception_t wf_log_warning(const char* message, const char* category, bool* result);

/**
 * @brief Log error
 * @param message Log message
 * @param category Log category
 * @param result Optional. true if logging is available
 * @return Error if occurred
 */
web_framework_exception_t wf_log_error(const char* message, const char* category, bool* result);

/**
 * @brief Log fatal error and exit program with exit code
 * @param message Log message
 * @param category Log category
 * @param exit_code Program exit code
 * @param result Optional. true if logging is available
 * @return Error if occurred
 */
web_framework_exception_t wf_log_fatal_error(const char* message, const char* category, int32_t exit_code, bool* result);

/**
 * @brief Set WebFramework logging verbosity
 * @param verbosity Log verbosity
 * @param result Optional. true if logging is available
 * @return Error if occurred
 */
web_framework_exception_t wf_set_log_verbosity(web_framework_log_verbosity_t verbosity, bool* result);
