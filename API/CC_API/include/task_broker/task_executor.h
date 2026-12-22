#pragma once

#include <stdlib.h>

#include "dll_handler.h"
#include "json_object.h"
#include "databases/database.h"
#include "databases/implementations/default_database.h"
#include "databases/implementations/redis_database.h"
#include "databases/implementations/sqlite_database.h"
#include "databases/implementations/postgres_database.h"

typedef void* task_executor_context_t;

/**
* Create custom task_executor_context_t function
* Used for loading function that creates task_executor_context_t instance
* @param struct_name Already defined struct name
*/
#define DEFINE_TASK_EXECUTOR(struct_name) WEB_FRAMEWORK_FUNCTIONS_API void* create_##struct_name##_task_cc_instance()	\
{	\
	return malloc(sizeof(struct_name));	\
}	\
	\
WEB_FRAMEWORK_FUNCTIONS_API void web_framework_cc_delete_task_##struct_name(void* implementation)	\
{	\
	free((struct_name*)implementation);	\
}	\
	\
WEB_FRAMEWORK_FUNCTIONS_API void web_framework_cc_task_execute_##struct_name(void* implementation, void* jsonData, void* context)

/**
* Create custom task_executor_context_t function
* Used for loading function that creates task_executor_context_t instance
* @param struct_name Create empty struct for stateless task executors
*/
#define DEFINE_DEFAULT_TASK_EXECUTOR(struct_name) typedef struct { char _; } struct_name; DEFINE_TASK_EXECUTOR(struct_name)

/**
* Get struct_name task_executor_context_t instance
* @param struct_name task_executor_context_t struct
*/
#define WF_GET_TASK_EXECUTOR_INSTANCE(struct_name) ((*struct_name)implementation)

/**
* Get task_executor_context_t JSON parameters
*/
#define WF_GET_TASK_EXECUTOR_ARGUMENTS() { .implementation = jsonData, .weak = true }

/**
* Get task_executor_context_t instance
*/
#define WF_GET_TASK_EXECUTOR_CONTEXT() ((task_executor_context_t)context)

/**
 * @brief Get file content
 * @param implementation task_executor_context_t instance
 * @param file_path Path to asset file from assets folder
 * @param result File content. Delete with free function
 * @param size File content size
 * @return Error if occurred
 */
web_framework_exception_t wf_get_file_task_executor_context(task_executor_context_t implementation, const char* file_path, char** result, size_t* size);

/**
 * @brief Process static files like .md
 * @param implementation task_executor_context_t instance
 * @param file_data Static file content
 * @param size fileData size
 * @param file_extension Supported processing extension
 * @param result Processed data
 * @param result_size Processed data size
 * @return Error if occurred
 */
web_framework_exception_t wf_process_static_file_task_executor_context(task_executor_context_t implementation, const char* file_data, size_t size, const char* file_extension, char** result, size_t* result_size);

/**
 * @brief Process .wfdp files
 * @param implementation task_executor_context_t instance
 * @param file_data WFDP file content
 * @param arguments Arguments for processing .wfdp file
 * @param result Processed data
 * @param result_size Processed data size
 * @return Error if occurred
 */
web_framework_exception_t wf_process_dynamic_file_task_executor_context(task_executor_context_t implementation, const char* file_data, size_t size, const json_object_t* arguments, char** result, size_t* result_size);

/**
 * @brief Tries to get database or create if can't get
 * @param implementation task_executor_context_t instance
 * @param database_name database_t name
 * @param implementation_name Macro from databases/implementations
 * @param result database_t instance
 * @return Error if occurred
 */
web_framework_exception_t wf_get_or_create_database_task_executor_context(task_executor_context_t implementation, const char* database_name, const char* implementation_name, database_t* result);

/**
 * @brief Get database
 * @param implementation task_executor_context_t instance
 * @param database_name database_t name
 * @param implementation_name Macro from databases/implementations
 * @param result database_t instance
 * @return Error if occurred
 */
web_framework_exception_t wf_get_database_task_executor_context(task_executor_context_t implementation, const char* database_name, const char* implementation_name, database_t* result);

/**
 * @brief Tries to get table from database or create if can't get
 * @param implementation task_executor_context_t instance
 * @param database_name database_t name
 * @param implementation_name Macro from databases/implementations
 * @param table_name Name of table
 * @param create_table_query Create table query if can't get table
 * @param result table_t instance
 * @return Error if occurred
 */
web_framework_exception_t wf_get_or_create_table_task_executor_context(task_executor_context_t implementation, const char* database_name, const char* implementation_name, const char* table_name, const char* create_table_query, table_t* result);

/**
 * @brief Get table from database
 * @param implementation task_executor_context_t instance
 * @param database_name database_t name
 * @param implementation_name Macro from databases/implementations
 * @param table_name Name of table
 * @param result table_t instance
 * @return Error if occurred
 */
web_framework_exception_t wf_get_table_task_executor_context(task_executor_context_t implementation, const char* database_name, const char* implementation_name, const char* table_name, table_t* result);
