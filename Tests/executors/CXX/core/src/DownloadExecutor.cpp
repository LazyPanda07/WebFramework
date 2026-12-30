#include "DownloadExecutor.h"

void DownloadExecutor::doGet(framework::HttpRequest& request, framework::HttpResponse& response)
{
	framework::JsonParser parser = request.getJson();
	const std::string& fileName = parser.get<std::string>("fileName");

	request.streamFile(fileName, response, fileName);
}

DEFINE_EXECUTOR(DownloadExecutor)
