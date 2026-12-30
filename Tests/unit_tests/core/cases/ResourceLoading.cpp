#include <fstream>

#include <gtest/gtest.h>

#include <HttpBuilder.h>
#include <HttpParser.h>
#include <Strings.h>

#include "utilities.h"

TEST(ResourceLoading, StreamFile)
{
	streams::IOSocketStream stream = utility::createSocketStream();
	json::JsonBuilder body;

	{
		body["fileName"] = "index.html";

		std::string request = web::HttpBuilder().getRequest().parameters("download").build(body);
		std::string result = (std::ostringstream() << std::ifstream("assets/index.html", std::ios::binary).rdbuf()).str();
		std::string response;

		stream << request;

		stream >> response;

		ASSERT_EQ(web::HttpParser(response).getBody(), result) << "Failed with: " << "index.html" << std::endl << result;
	}

	{
		body["fileName"] = "page.html";

		std::string request = web::HttpBuilder().getRequest().parameters("download").build(body);
		std::string result = (std::ostringstream() << std::ifstream("assets/package/page.html", std::ios::binary).rdbuf()).str();
		std::string response;

		utility::strings::replaceAllByRef(result, "\r\n", "\n");

		stream << request;

		stream >> response;

		ASSERT_EQ(web::HttpParser(response).getBody(), result) << "Failed with: " << "page.html" << std::endl << response;
	}
}

TEST(ResourceLoading, Index)
{
	streams::IOSocketStream stream = utility::createSocketStream();
	std::string request = web::HttpBuilder().getRequest().parameters("index.html").build();
	std::string response;

	stream << request;

	stream >> response;

	ASSERT_EQ(web::HttpParser(response).getBody(), (std::ostringstream() << std::ifstream("assets/index.html", std::ios::binary).rdbuf()).str());
}

TEST(ResourceLoading, PageMD)
{
	streams::IOSocketStream stream = utility::createSocketStream();
	std::string html;
	std::string md;

	{
		std::string request = web::HttpBuilder().getRequest().parameters("page.html").build();
		std::string response;

		stream << request;

		stream >> response;

		html = utility::strings::replaceAll(web::HttpParser(response).getBody(), "\r", "");
	}

	{
		std::string request = web::HttpBuilder().getRequest().parameters("page.md").build();
		std::string response;

		stream << request;

		stream >> response;

		md = web::HttpParser(response).getBody();
	}

	ASSERT_EQ(html, md) << html << std::endl << md;
}

TEST(ResourceLoading, DynamicResources)
{
	streams::IOSocketStream stream = utility::createSocketStream();

	{
		std::string request = web::HttpBuilder().postRequest().parameters("dynamic_resources").build
		(
			json::JsonBuilder().append("data", "Hello, World!")
		);
		std::string response;

		stream << request;

		stream >> response;

		ASSERT_EQ(web::HttpParser(response).getBody(), "Hello, World!");
	}

	{
		streams::IOSocketStream stream = utility::createSocketStream();
		std::string html;
		std::string md;

		{
			std::string request = web::HttpBuilder().getRequest().parameters("dynamic_resources").build();
			std::string response;

			stream << request;

			stream >> response;

			html = utility::strings::replaceAll(web::HttpParser(response).getBody(), "\r", "");
		}

		{
			std::string request = web::HttpBuilder().getRequest().parameters("page.md").build();
			std::string response;

			stream << request;

			stream >> response;

			md = web::HttpParser(response).getBody();
		}

		ASSERT_EQ(html, md) << html << std::endl << md;
	}
}

TEST(ResourceLoading, EmptyExtension)
{
	streams::IOSocketStream stream = utility::createSocketStream();
	std::string request = web::HttpBuilder().getRequest().parameters("empty_extension_file").build();
	std::string response;

	stream << request;
	stream >> response;

	ASSERT_EQ(web::HttpParser(response).getBody(), "This is a file without extension.");
}

TEST(ResourceLoading, ProtectedAssets)
{
	streams::IOSocketStream stream = utility::createSocketStream();
	std::string request = web::HttpBuilder().getRequest().parameters("protected_asset.txt").build();
	std::string response;

	stream << request;
	stream >> response;

	ASSERT_EQ(web::HttpParser(response).getResponseCode(), web::ResponseCodes::forbidden);
}
