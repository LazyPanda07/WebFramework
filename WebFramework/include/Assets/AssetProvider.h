#pragma once

#include <FileManager.h>

namespace framework::asset
{
	class AssetProvider
	{
	protected:
		const std::vector<std::filesystem::path> assetsPaths;
		file_manager::FileManager& fileManager;

	public:
		AssetProvider(const std::vector<std::filesystem::path>& assetsPaths, std::shared_ptr<threading::ThreadPool> threadPool);

		virtual bool exists(const std::filesystem::path& filePath) const = 0;

		virtual void getAsset(std::string_view filePath, std::string& result) = 0;

		virtual std::unique_ptr<std::istream> getAssetStream(std::string_view filePath) = 0;

		virtual const std::vector<std::filesystem::path>& getPathsToAssets() const = 0;

		virtual ~AssetProvider() = default;
	};
}
