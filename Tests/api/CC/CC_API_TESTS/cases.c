#include "cases.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include <import.h>
#include <json_object.h>
#include <utility/web_framework_utility.h>

#ifdef __LINUX__
#include <unistd.h>
#else
#include <Windows.h>

#pragma warning(disable: 6011)
#pragma warning(disable: 6386)
#endif

static web_framework_t server;

static char* getConfigurationData()
{
	FILE* in = fopen("multi_threaded_config.json", "r");
	size_t size = 0;
	size_t index = 0;
	char* data = NULL;
	int c;

	while ((c = fgetc(in)) != EOF)
	{
		if (c != '\r')
		{
			size++;
		}
	}

	data = malloc(size + 1);

	data[size] = 0;

	fseek(in, 0, SEEK_SET);

	while ((c = fgetc(in)) != EOF)
	{
		if (c != '\r')
		{
			data[index++] = c;
		}
	}

	fclose(in);

	return data;
}

static config_t create_config()
{
	config_t result;

	wf_create_config_from_path("multi_threaded_config.json", &result);

	return result;
}

void initialize()
{
	wf_initialize_web_framework("");

	wf_create_web_framework_from_path("proxy_config.json", &server);
}

void config_constructors(bool* configuration, bool* basePath, bool* rawConfiguration)
{
	config_t config_from_path = create_config();
	config_t config_from_strings;
	char* data = getConfigurationData();
	char currentDirectory[4096];

	memset(currentDirectory, 0, sizeof(currentDirectory));

#ifdef __LINUX__
	getcwd(currentDirectory, sizeof(currentDirectory));
#else
	GetCurrentDirectoryA(sizeof(currentDirectory), currentDirectory);
#endif

	wf_create_config_from_string(data, currentDirectory, &config_from_strings);

	free(data);

	{
		web_framework_string_t from_path_string;
		web_framework_string_t from_strings_string;

		wf_get_configuration(config_from_path, &from_path_string);
		wf_get_configuration(config_from_strings, &from_strings_string);

		*configuration = strcmp(wf_get_data_from_string(from_path_string), wf_get_data_from_string(from_strings_string));

		wf_delete_string(from_path_string);
		wf_delete_string(from_strings_string);
	}

	{
		web_framework_string_t from_path_string;
		web_framework_string_t from_strings_string;

		wf_get_base_path(config_from_path, &from_path_string);
		wf_get_base_path(config_from_strings, &from_strings_string);

		*basePath = strcmp(wf_get_data_from_string(from_path_string), wf_get_data_from_string(from_strings_string));

		wf_delete_string(from_path_string);
		wf_delete_string(from_strings_string);
	}

	{
		char* from_path_string;
		char* from_strings_string;

		wf_get_raw_configuration(config_from_path, &from_path_string);
		wf_get_raw_configuration(config_from_strings, &from_strings_string);

		*rawConfiguration = strcmp(from_path_string, from_strings_string);
	}

	wf_delete_config(config_from_path);
	wf_delete_config(config_from_strings);
}

void config_override_string(bool* assertTrue)
{
	config_t config = create_config();
	web_framework_string_t data = NULL;

	wf_override_configuration_string(config, "webServerType", "threadPool", true);

	wf_get_configuration(config, &data);

	*assertTrue = strstr(wf_get_data_from_string(data), "\"webServerType\": \"threadPool\"") != NULL;

	wf_delete_string(data);
	wf_delete_config(config);
}

void config_override_integer(bool* assertTrue)
{
	config_t config = create_config();
	web_framework_string_t data = NULL;

	wf_override_configuration_integer(config, "cachingSize", 0, true);

	wf_get_configuration(config, &data);

	*assertTrue = strstr(wf_get_data_from_string(data), "\"cachingSize\": 0") != NULL;

	wf_delete_string(data);
	wf_delete_config(config);
}

void config_override_bool(bool* assertTrue)
{
	config_t config = create_config();
	web_framework_string_t data = NULL;

	wf_override_configuration_boolean(config, "usingLogging", false, true);

	wf_get_configuration(config, &data);

	*assertTrue = strstr(wf_get_data_from_string(data), "\"usingLogging\": false") != NULL;

	wf_delete_string(data);
	wf_delete_config(config);
}

void config_override_string_array(bool* assertFalse)
{
	config_t config = create_config();
	web_framework_string_t data = NULL;
	web_framework_string_t raw_data = NULL;
	const char** values = malloc(sizeof(const char*));

	values[0] = "anotherSource";

	wf_override_configuration_string_array(config, "loadSources", values, true, 1);

	wf_get_configuration(config, &data);
	wf_get_configuration(config, &raw_data);

	*assertFalse = strcmp(wf_get_data_from_string(data), wf_get_data_from_string(raw_data));

	wf_delete_string(data);
	wf_delete_string(raw_data);
	wf_delete_config(config);

	free(values);
}

void config_override_integer_array(bool* assertFalse)
{
	config_t config = create_config();
	web_framework_string_t data = NULL;
	web_framework_string_t raw_data = NULL;
	int64_t* values = malloc(sizeof(int64_t));

	values[0] = 15;

	wf_override_configuration_integer_array(config, "port", values, true, 1);

	wf_get_configuration(config, &data);
	wf_get_configuration(config, &raw_data);

	*assertFalse = strcmp(wf_get_data_from_string(data), wf_get_data_from_string(raw_data));

	wf_delete_string(data);
	wf_delete_string(raw_data);
	wf_delete_config(config);

	free(values);
}

void generateSha256(bool* assertTrue, char** outErrorMessage)
{
	const char* data = "qwe";
	const char* hash = "489CD5DBC708C7E541DE4D7CD91CE6D0F1613573B7FC5B40D3942CCB9555CF35";
	size_t size = strlen(data);
	web_framework_string_t result;

	wf_generate_sha256(data, size, &result);

	const char* temp = wf_get_data_from_string(result);

	*assertTrue = !strcmp(temp, hash);

	if (!*assertTrue)
	{
		*outErrorMessage = calloc(strlen(temp) + 1, sizeof(char));

		memcpy(*outErrorMessage, temp, strlen(temp));
	}

	wf_delete_string(result);
}

void logTest(bool* assertTrue)
{
	wf_set_log_verbosity(VERBOSE_VERBOSITY, assertTrue);

	if (!*assertTrue)
	{
		return;
	}

	wf_log_verbose("Verbose CC API", "LogCC", assertTrue);

	if (!*assertTrue)
	{
		return;
	}

	wf_log_info("Info CC API", "LogCC", assertTrue);

	if (!*assertTrue)
	{
		return;
	}

	wf_log_warning("Warning CC API", "LogCC", assertTrue);

	if (!*assertTrue)
	{
		return;
	}

	wf_log_error("Error CC API", "LogCC", assertTrue);

	wf_delete_web_framework(server);
}
