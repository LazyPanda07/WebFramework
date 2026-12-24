#include "Assets/DefaultAssetProvider.h"

#include <Exceptions/FileDoesNotExistException.h>

#include "Utility/ReadOnlyBuffer.h"

namespace framework::asset
{
	void DefaultAssetProvider::readFile(std::string& result, std::unique_ptr<file_manager::ReadFileHandle>&& handle)
	{
		result = handle->readAllData();
	}

	DefaultAssetProvider::DefaultAssetProvider(const std::vector<std::filesystem::path>& assetsPath, std::shared_ptr<threading::ThreadPool> threadPool) :
		AssetProvider(assetsPath, threadPool)
	{

	}

	bool DefaultAssetProvider::exists(const std::filesystem::path& filePath) const
	{
		return std::ranges::any_of(assetsPaths, [this, &filePath](const std::filesystem::path& assetsPath) { return fileManager.exists(assetsPath / filePath); });
	}

	void DefaultAssetProvider::getAsset(std::string_view filePath, std::string& result)
	{
		if (std::filesystem::path(filePath).is_absolute())
		{
			fileManager.readBinaryFile(filePath, std::bind(&DefaultAssetProvider::readFile, std::ref(result), std::placeholders::_1));

			return;
		}

		std::vector<std::filesystem::path> exceptionPaths;

		for (const std::filesystem::path& assetsPath : assetsPaths)
		{
			std::filesystem::path assetFilePath(assetsPath / filePath);

			if (!std::filesystem::exists(assetFilePath))
			{
				exceptionPaths.emplace_back(std::move(assetFilePath));

				continue;
			}

			fileManager.readBinaryFile(assetFilePath, std::bind(&DefaultAssetProvider::readFile, std::ref(result), std::placeholders::_1));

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

	std::unique_ptr<std::istream> DefaultAssetProvider::getAssetStream(std::string_view filePath)
	{
		std::vector<std::filesystem::path> exceptionPaths;

		for (const std::filesystem::path& assetsPath : assetsPaths)
		{
			std::filesystem::path assetFilePath(assetsPath / filePath);

			if (!std::filesystem::exists(assetFilePath))
			{
				exceptionPaths.emplace_back(std::move(assetFilePath));

				continue;
			}

			file_manager::Cache& cache = fileManager.getCache();

			if (cache.contains(assetFilePath))
			{
				std::string_view cacheData = cache.getCacheData(assetFilePath);

				return std::make_unique<std::istream>(new utility::ReadOnlyBuffer(cacheData, 0, cacheData.size()));
			}

			return std::make_unique<std::ifstream>(assetFilePath, std::ios::binary);
		}

		std::string exceptionMessage;

		for (const std::filesystem::path& exceptionPath : exceptionPaths)
		{
			exceptionMessage += std::format("{}, ", exceptionPath.string());
		}

		exceptionMessage.pop_back();
		exceptionMessage.pop_back();

		throw file_manager::exceptions::FileDoesNotExistException(exceptionMessage);

		return {};
	}

	const std::vector<std::filesystem::path>& DefaultAssetProvider::getPathsToAssets() const
	{
		return assetsPaths;
	}
}
