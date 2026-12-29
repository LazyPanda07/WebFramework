#include "CookieExecutor.h"

void CookieExecutor::doGet(framework::HttpRequest& request, framework::HttpResponse& response)
{
	const std::unordered_map<std::string, std::string>& cookies = request.getCookies();

	if (auto it = cookies.find("customCookie"); it != cookies.end())
	{
		response.setBody(std::format("Cookie is received: {}", it->second));
	}
	else
	{
		response.addCookie("customCookie", "customCookieValue");
	}
}

DEFINE_EXECUTOR(CookieExecutor)
