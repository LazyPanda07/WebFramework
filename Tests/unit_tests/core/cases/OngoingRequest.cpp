#include <gtest/gtest.h>

#include <HttpBuilder.h>
#include <HttpParser.h>

#include "utilities.h"

TEST(OngoingRequest, Request)
{
	streams::IOSocketStream stream = utility::createSocketStream();
	std::string request = web::HttpBuilder().getRequest().parameters("ongoing_request").build();
	std::string response;

	stream << request;

	stream >> response;

	web::HttpParser parser(response);

	const std::vector<json::JsonObject>& data = parser.getJson().get<std::vector<json::JsonObject>>("data");

	ASSERT_EQ(data.size(), 3) << parser.getBody();

	for (size_t i = 0; i < data.size(); i++)
	{
		ASSERT_EQ(data[i].get<int32_t>(), i + 1) << parser.getBody();
	}
}
