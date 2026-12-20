#pragma once

#include "sql_result.h"

typedef void* table_t;

/**
 * @brief Execute SQL query
 * @param implementation table_t instance
 * @param query SQL query
 * @param values SQL placeholders like (? or $1)
 * @param size Size of values array
 * @param result SQL query execute result
 * @return Error if occurred
 */
web_framework_exception_t wf_execute_query(table_t implementation, const char* query, const sql_value_t* values, size_t size, sql_result_t* result);

/**
 * @brief Delete sql_result_t
 * @param implementation table_t instance
 * @param result sql_result_t instance
 * @return Error if occurred
 */
web_framework_exception_t wf_delete_sql_result(table_t implementation, sql_result_t result);

/**
 * @brief Get table name
 * @param implementation table_t instance 
 * @param result Name of table
 * @return Error if occurred
 */
web_framework_exception_t wf_get_table_name(table_t implementation, char** result);
