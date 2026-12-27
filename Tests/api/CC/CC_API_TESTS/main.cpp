#include "gtest/gtest.h"

extern "C"
{
#include "cases.h"
}

TEST(API, ConfigConstructors)
{
	bool configuration;
	bool basePath;
	bool rawConfiguration;

	config_constructors(&configuration, &basePath, &rawConfiguration);

	ASSERT_FALSE(configuration);
	ASSERT_FALSE(basePath);
	ASSERT_FALSE(rawConfiguration);
}

TEST(API, ConfigOverrideString)
{
	bool assertTrue;

	config_override_string(&assertTrue);

	ASSERT_TRUE(assertTrue);
}

TEST(API, ConfigOverrideInteger)
{
	bool assertTrue;

	config_override_integer(&assertTrue);

	ASSERT_TRUE(assertTrue);
}

TEST(API, ConfigOverrideBool)
{
	bool assertTrue;

	config_override_bool(&assertTrue);

	ASSERT_TRUE(assertTrue);
}

TEST(API, ConfigOverrideStringArray)
{
	bool assertFalse;

	config_override_string_array(&assertFalse);

	ASSERT_FALSE(assertFalse);
}

TEST(API, ConfigOverrideIntegerArray)
{
	bool assertFalse;

	config_override_integer_array(&assertFalse);

	ASSERT_FALSE(assertFalse);
}

TEST(API, SHA256)
{
	bool assertTrue;
	char* outErrorMessage = nullptr;

	generateSha256(&assertTrue, &outErrorMessage);

	ASSERT_TRUE(assertTrue) << outErrorMessage;
}

TEST(API, Log)
{
	bool assertTrue;

	logTest(&assertTrue);

	ASSERT_TRUE(assertTrue);
}

int main(int argc, char** argv)
{
	testing::InitGoogleTest(&argc, argv);

	initialize();

	return RUN_ALL_TESTS();
}
