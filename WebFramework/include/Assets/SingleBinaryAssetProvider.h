#pragma once

#include "AssetProvider.h"

#include "SingleBinaryAsset.h"

namespace framework::asset
{
	class SingleBinaryAssetProvider : public AssetProvider
	{
	private:
		std::vector<SingleBinaryAsset> assets;
		std::vector<std::filesystem::path> paths;

	public:
		SingleBinaryAssetProvider(const std::vector<std::filesystem::path>& assetsPaths, std::shared_ptr<threading::ThreadPool> threadPool, const std::filesystem::path& binaryAssetPath, bool fullyLoad);

		bool exists(const std::filesystem::path& filePath) const override;

		void getAsset(std::string_view filePath, std::string& result) override;

		std::unique_ptr<std::istream> getAssetStream(std::string_view filePath) override;

		const std::vector<std::filesystem::path>& getPathsToAssets() const override;

		~SingleBinaryAssetProvider() = default;
	};
}
