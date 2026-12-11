#include "Assets/AssetProvider.h"

namespace framework::asset
{
	AssetProvider::AssetProvider(const std::vector<std::filesystem::path>& assetsPaths, std::shared_ptr<threading::ThreadPool> threadPool) :
		assetsPaths(assetsPaths),
		fileManager(file_manager::FileManager::getInstance(threadPool))
	{

	}
}
