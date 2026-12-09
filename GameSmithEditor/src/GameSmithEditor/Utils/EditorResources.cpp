#include "EditorResources.h"
#include "GameSmithEngine.h"
#include <filesystem>

using recursive_directory_iterator = std::filesystem::recursive_directory_iterator;

namespace GameSmithEditor {
	std::string FindFileWithPrefix(const std::string subFolder, const std::string prefix) {
		// Implementation for finding file with prefix

		auto assetManager = GameSmith::AssetManager::GetInstance();
		const auto& resourceRegistry = assetManager->GetAssetDirectories();
		GE_APP_ASSERT(resourceRegistry.contains(EDITOR_BUILTIN_ASSETS_FOLDER), "No EditorResource database registered in the asset manager");

		std::string path = resourceRegistry.at(EDITOR_BUILTIN_ASSETS_FOLDER);
		if (subFolder != "") {
			path += "\\" + subFolder;
		}

		if (std::filesystem::exists(path)) {
			for (const auto& entry : std::filesystem::directory_iterator(path)) {
				auto fileName = entry.path().filename().string();
				if (entry.is_regular_file() && fileName.starts_with(prefix) && !fileName.ends_with(".meta")) {
					return entry.path().string();
				}
			}
		}

		return "";
	}

	std::string ResolveEditorResourceFile(const std::string subPath) {
		// Implementation for resolving editor resource file path
		auto assetManager = GameSmith::AssetManager::GetInstance();
		const auto& resourceRegistry = assetManager->GetAssetDirectories();
		GE_APP_ASSERT(resourceRegistry.contains(EDITOR_BUILTIN_ASSETS_FOLDER), "No EditorResource database registered in the asset manager");
		std::string path = resourceRegistry.at(EDITOR_BUILTIN_ASSETS_FOLDER);

		return path + "\\" + subPath;
	}
};