#pragma once

#include <stdbool.h>

void initialize();

void config_constructors(bool* configuration, bool* basePath, bool* rawConfiguration);

void config_override_string(bool* assertTrue);

void config_override_integer(bool* assertTrue);

void config_override_bool(bool* assertTrue);

void config_override_string_array(bool* assertFalse);

void config_override_integer_array(bool* assertFalse);

void generateSha256(bool* assertTrue, char** outErrorMessage);

void logTest(bool* assertTrue);
