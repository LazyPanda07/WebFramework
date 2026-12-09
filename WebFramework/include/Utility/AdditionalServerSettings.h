#pragma once

#include <filesystem>

#include <JsonParser.h>

namespace framework::utility
{
	struct AdditionalServerSettings
	{
	private:
		AdditionalServerSettings();

	public:
		std::vector<std::string> userAgentFilter;
		size_t largeBodySizeThreshold;
		size_t largeBodyPacketSize;
		std::vector<std::filesystem::path> assetsPaths;
		std::filesystem::path templatesPath;
		uint64_t cachingSize;
		bool dynamicFunctionValidation;

	public:
		static AdditionalServerSettings createSettings(const json::JsonParser& parser, const std::filesystem::path& basePath);

	public:
		~AdditionalServerSettings() = default;
	};
}
