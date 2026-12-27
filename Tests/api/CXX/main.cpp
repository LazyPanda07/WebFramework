#include "gtest/gtest.h"

#include <filesystem>
#include <fstream>

#include <import.hpp>
#include <Utility/WebFrameworkUtility.hpp>

std::string getConfiguration()
{
	std::ifstream in("multi_threaded_config.json");
	std::ostringstream os;
	std::string result;

	os << in.rdbuf();

	for (char c : os.str())
	{
		if (c == '\r')
		{
			continue;
		}

		result += c;
	}

	return result;
}

framework::utility::Config createConfig()
{
	return framework::utility::Config("multi_threaded_config.json");
}

TEST(API, ConfigConstructors)
{
	framework::utility::Config configFromPath = createConfig();
	framework::utility::Config configFromStrings(getConfiguration(), std::filesystem::current_path().string());

	ASSERT_EQ(configFromPath.getRawConfiguration(), configFromStrings.getRawConfiguration());
	ASSERT_EQ(configFromPath.getConfiguration(), configFromStrings.getConfiguration());
	ASSERT_EQ(configFromPath.getBasePath(), configFromStrings.getBasePath());
}

TEST(API, ConfigOverrideString)
{
	framework::utility::Config config = createConfig();

	config.overrideConfiguration("webServerType", "threadPool");

	ASSERT_NE(config.getConfiguration().find(R"("webServerType": "threadPool")"), std::string::npos);
}

TEST(API, ConfigOverrideInteger)
{
	framework::utility::Config config = createConfig();

	config.overrideConfiguration("cachingSize", 0LL);

	ASSERT_NE(config.getConfiguration().find(R"("cachingSize": 0)"), std::string::npos);
}

TEST(API, ConfigOverrideBool)
{
	framework::utility::Config config = createConfig();

	config.overrideConfiguration("usingLogging", false);

	ASSERT_NE(config.getConfiguration().find(R"("usingLogging": false)"), std::string::npos);
}

TEST(API, ConfigOverrideStringArray)
{
	framework::utility::Config config = createConfig();

	config.overrideConfiguration("loadSources", std::vector<std::string>{ "anotherSource" });

	ASSERT_NE(config.getRawConfiguration(), config.getConfiguration());
}

TEST(API, ConfigOverrideIntegerArray)
{
	framework::utility::Config config = createConfig();

	config.overrideConfiguration("port", std::vector<int64_t>{ 15 });

	ASSERT_NE(config.getRawConfiguration(), config.getConfiguration());
}

TEST(API, Utility)
{
	ASSERT_EQ(framework::utility::encoding::generateSha256("qwe"), "489CD5DBC708C7E541DE4D7CD91CE6D0F1613573B7FC5B40D3942CCB9555CF35");
}

TEST(API, Log)
{
	ASSERT_TRUE(framework::utility::log::setVerbosity(framework::utility::log::WebFrameworkVerbosity::verbose));

	ASSERT_TRUE(framework::utility::log::verbose("Verbose CXX API {}", "LogCXX", __LINE__));
	ASSERT_TRUE(framework::utility::log::info("Info CXX API {}", "LogCXX", __LINE__));
	ASSERT_TRUE(framework::utility::log::warning("Warning CXX API {}", "LogCXX", __LINE__));
	ASSERT_TRUE(framework::utility::log::error("Error CXX API {}", "LogCXX", __LINE__));
}

int main(int argc, char** argv) try
{
	testing::InitGoogleTest(&argc, argv);

	framework::utility::initializeWebFramework();

	framework::WebFramework framework
	(
		R"({
  "WebServer": {
    "ip": "127.0.0.1",
    "port": 15000,
    "timeout": 0
  },
  "Proxy": {
    "proxiedServers": []
  },
  "WebFramework": {
    "settingsPaths": [],
    "loadSources": [
      "current"
    ],
    "assetsPath": "assets",
    "templatesPath": "templates",
    "cachingSize": 536870912,
    "webServerType": "proxy",
  },
  "Logging": {
    "usingLogging": true,
    "dateFormat": "DMY",
    "logFileSize": 134217728
  }
})",
std::filesystem::current_path().string()
);

	return RUN_ALL_TESTS();
}
catch (const std::exception& e)
{
	std::cerr << e.what() << std::endl;

	return 1;
}
