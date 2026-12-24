#include "Utility/ExecutorsUtility.h"

#include <array>
#include <stdexcept>
#include <format>

#include <Log.h>

#include "ExecutorsConstants.h"

static constexpr bool equals(std::string_view first, std::string_view second) noexcept
{
	if (first.size() != second.size())
	{
		return false;
	}

	switch (first.size())
	{
	case 5: if (((first[4] | 0x20) != (second[4] | 0x20))) return false; [[fallthrough]];
	case 6: if (((first[5] | 0x20) != (second[5] | 0x20))) return false; [[fallthrough]];
	case 4: if (((first[3] | 0x20) != (second[3] | 0x20))) return false; [[fallthrough]];
	case 3: if (((first[2] | 0x20) != (second[2] | 0x20))) return false; [[fallthrough]];
	case 2: if (((first[1] | 0x20) != (second[1] | 0x20))) return false; [[fallthrough]];
	case 1: if (((first[0] | 0x20) != (second[0] | 0x20))) return false; [[fallthrough]];
	default: return true;
	}
}

namespace framework::utility
{
	ExecutorApiType getExecutorApiType(std::string_view name)
	{
		constexpr std::array<std::string_view, static_cast<size_t>(ExecutorApiType::count)> types =
		{
			json_settings::ccExecutorKey,
			json_settings::cxxExecutorKey,
			json_settings::pythonExecutorKey,
			json_settings::csharpExecutorKey
		};

		for (size_t i = 0; i < types.size(); i++)
		{
			if (equals(types[i], name))
			{
				return static_cast<ExecutorApiType>(i);
			}
		}

		throw std::runtime_error(std::format("Wrong executor type name: {}", name));

		return ExecutorApiType::count;
	}

	std::function<std::string(const std::vector<std::string>&)> createCxxDynamicFunction(const char* (*function)(const char** arguments, size_t argumentsNumber), void(*deleter)(char* result))
	{
		return
			[function, deleter](const std::vector<std::string>& arguments) -> std::string
			{
				std::vector<const char*> temp(arguments.size());

				for (size_t i = 0; i < arguments.size(); i++)
				{
					temp[i] = arguments[i].data();
				}

				const char* tempResult = function(temp.data(), arguments.size());
				std::string result(tempResult);

				if (deleter)
				{
					deleter(const_cast<char*>(tempResult));
				}

				return result;
			};
	}

	bool escapeFromAssets(const std::vector<std::filesystem::path>& basePaths, const std::filesystem::path& filePath)
	{
		for (const std::filesystem::path& basePath : basePaths)
		{
			size_t basePathSize = basePath.string().size();
			std::filesystem::path temp;

			if (filePath.is_absolute())
			{
				temp = filePath;
			}
			else
			{
				temp = basePath / filePath;
			}

			std::error_code errorCode;

			temp = std::filesystem::absolute(temp, errorCode);

			if (errorCode)
			{
				if (Log::isValid())
				{
					Log::info("{} is error path", "LogAssets", filePath.string());
				}

				return true;
			}

			while (true)
			{
				if (temp.string().size() < basePathSize)
				{
					break;
				}

				std::filesystem::path parentPath = temp.parent_path();

				if (parentPath == basePath)
				{
					if (Log::isValid())
					{
						Log::info("{} is valid asset", "LogAssets", filePath.string());
					}

					return false;
				}

				temp = std::move(parentPath);
			}
		}

		if (Log::isValid())
		{
			Log::info("{} is escaping from assets", "LogAssets", filePath.string());
		}

		return true;
	}
}
