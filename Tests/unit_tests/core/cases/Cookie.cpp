#include <gtest/gtest.h>

#include <format>
#include <filesystem>
#include <fstream>
#include <sstream>

#include <HttpParser.h>

#include "settings.h"

TEST(Cookie, Set)
{
	constexpr std::string_view httpUrl = "http://127.0.0.1:8080/cookie";
	constexpr std::string_view httpsUrl = "https://127.0.0.1:8080/cookie";

	int errorCode = std::system(std::format(R"(curl --max-time 1800 --insecure -c cookies.txt {} -o cookie_response.txt -s)", (useHTTPS ? httpsUrl : httpUrl)).data());

	ASSERT_EQ(errorCode, 0);
	ASSERT_EQ(std::filesystem::file_size("cookie_response.txt"), 0);

	std::filesystem::remove("cookie_response.txt");
}

TEST(Cookie, Get)
{
	constexpr std::string_view httpUrl = "http://127.0.0.1:8080/cookie";
	constexpr std::string_view httpsUrl = "https://127.0.0.1:8080/cookie";

	int errorCode = std::system(std::format(R"(curl --max-time 1800 --insecure -b cookies.txt {} -o cookie_response.txt -s)", (useHTTPS ? httpsUrl : httpUrl)).data());

	ASSERT_EQ(errorCode, 0);
	ASSERT_EQ((std::ostringstream() << std::ifstream("cookie_response.txt").rdbuf()).str(), "Cookie is received: customCookieValue");

	std::filesystem::remove("cookie_response.txt");
}
