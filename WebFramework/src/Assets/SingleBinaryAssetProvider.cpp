#include "Assets/SingleBinaryAssetProvider.h"

#include <Exceptions/FileDoesNotExistException.h>

namespace framework::asset
{
	SingleBinaryAssetProvider::SingleBinaryAssetProvider(const std::vector<std::filesystem::path>& assetsPaths, std::shared_ptr<threading::ThreadPool> threadPool, const std::filesystem::path& binaryAssetPath, bool fullyLoad) :
		AssetProvider(assetsPaths, threadPool)
	{
		for (const std::filesystem::path& assetsPath : assetsPaths)
		{
			std::filesystem::path assetPath(assetsPath / binaryAssetPath);

			if (!std::filesystem::exists(assetPath))
			{
				continue;
			}

			assets.emplace_back(assetPath, fullyLoad);
			paths.emplace_back(std::move(assetPath));
		}
	}

	bool SingleBinaryAssetProvider::exists(const std::filesystem::path& filePath) const
	{
		return std::ranges::any_of(assets, [&filePath](const SingleBinaryAsset& asset) { return asset.exists(filePath); });
	}

	void SingleBinaryAssetProvider::getAsset(std::string_view filePath, std::string& result)
	{
		std::vector<std::filesystem::path> exceptionPaths;

		for (const SingleBinaryAsset& asset : assets)
		{
			if (!asset.exists(filePath))
			{
				exceptionPaths.emplace_back(asset.getAsset());

				continue;
			}

			if (asset.isFullyLoad())
			{
				result = asset[filePath];
			}
			else
			{
				file_manager::Cache& cache = fileManager.getCache();

				if (cache.contains(filePath))
				{
					result = cache[filePath];
				}
				else
				{
					result = asset[filePath];

					if (result.size())
					{
						cache.appendCache(filePath, result);
					}
				}
			}

			return;
		}

		std::string exceptionMessage;

		for (const std::filesystem::path& exceptionPath : exceptionPaths)
		{
			exceptionMessage += std::format("{}, ", exceptionPath.string());
		}

		exceptionMessage.pop_back();
		exceptionMessage.pop_back();

		throw file_manager::exceptions::FileDoesNotExistException(exceptionMessage);
	}

	std::unique_ptr<std::istream> SingleBinaryAssetProvider::getAssetStream(std::string_view filePath)
	{
		std::vector<std::filesystem::path> exceptionPaths;

		for (const SingleBinaryAsset& asset : assets)
		{
			if (!asset.exists(filePath))
			{
				exceptionPaths.emplace_back(asset.getAsset());

				continue;
			}

			return asset.getFileStream(filePath);
		}

		std::string exceptionMessage;

		for (const std::filesystem::path& exceptionPath : exceptionPaths)
		{
			exceptionMessage += std::format("{}, ", exceptionPath.string());
		}

		exceptionMessage.pop_back();
		exceptionMessage.pop_back();

		throw file_manager::exceptions::FileDoesNotExistException(exceptionMessage);
	}

	const std::vector<std::filesystem::path>& SingleBinaryAssetProvider::getPathsToAssets() const
	{
		return paths;
	}
}
