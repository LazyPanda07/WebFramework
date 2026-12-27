#pragma once

#include "dll_handler.h"

typedef void heuristic_t;

#ifdef __LINUX__
#define WEB_FRAMEWORK_HEURISTIC_FUNCTIONS_API __attribute__((visibility("default"))) __attribute__((used))
#else
#define WEB_FRAMEWORK_HEURISTIC_FUNCTIONS_API __declspec(dllexport)
#endif

#define GENERATE_HEURISTIC_BODY() const char* ip; const char* port; bool useHTTPS

#define DEFINE_HEURISTIC(struct_name) WEB_FRAMEWORK_HEURISTIC_FUNCTIONS_API void* create_##struct_name##_cc_heuristic(const char* ip, const char* port)	\
{	\
	struct_name* result = (struct_name*)malloc(sizeof(struct_name));	\
	\
	result->ip = ip;	\
	result->port = port;	\
	\
	return result;	\
}	\
	\
WEB_FRAMEWORK_HEURISTIC_FUNCTIONS_API const char* web_framework_cc_heuristic_get_ip_##struct_name(void* heuristic)	\
{	\
	return ((struct_name*)heuristic)->ip;	\
}	\
	\
WEB_FRAMEWORK_HEURISTIC_FUNCTIONS_API const char* web_framework_cc_heuristic_get_port_##struct_name(void* heuristic)	\
{	\
	return ((struct_name*)heuristic)->port;	\
}	\
	\
WEB_FRAMEWORK_HEURISTIC_FUNCTIONS_API void web_framework_cc_delete_heuristic_##struct_name(void* heuristic)	\
{	\
	free((struct_name*)heuristic);	\
}

/**
* Create custom heuristic_t function
* Used for loading function that creates heuristic_t instance
* @param struct_name Create empty struct for heuristic
*/
#define DEFINE_DEFAULT_HEURISTIC(struct_name) typedef struct { GENERATE_HEURISTIC_STRUCT_BODY(); } struct_name; DEFINE_HEURISTIC(struct_name)

/**
 * Create initialization function
 * @param struct_name heuristic_t name
 */
#define DEFINE_HEURISTIC_INIT(struct_name) WEB_FRAMEWORK_HEURISTIC_FUNCTIONS_API void web_framework_cc_heuristic_init_##struct_name(heuristic_t* heuristic)

/**
* Create calculation heuristic function
* @param struct_name heuristic_t name
*/
#define DEFINE_HEURISTIC_FUNCTION(struct_name) WEB_FRAMEWORK_HEURISTIC_FUNCTIONS_API uint64_t web_framework_cc_heuristic_operator_##struct_name(heuristic_t* heuristic)

/**
* Create on start function
* @param struct_name heuristic_t name
*/
#define DEFINE_HEURISTIC_ON_START(struct_name) WEB_FRAMEWORK_HEURISTIC_FUNCTIONS_API uint64_t web_framework_cc_heuristic_on_start_##struct_name(heuristic_t* heuristic)

/**
* Create on end function
* @param struct_name heuristic_t name
*/
#define DEFINE_HEURISTIC_ON_END(struct_name) WEB_FRAMEWORK_HEURISTIC_FUNCTIONS_API uint64_t web_framework_cc_heuristic_on_end_##struct_name(heuristic_t* heuristic)
