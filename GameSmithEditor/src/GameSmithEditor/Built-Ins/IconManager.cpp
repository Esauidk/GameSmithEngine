#include "IconManager.h"
#include "GameSmithEditor/Utils/EditorResources.h"

#include <filesystem>

using recursive_directory_iterator = std::filesystem::recursive_directory_iterator;

namespace GameSmithEditor {
	IconManager* IconManager::s_Instance = nullptr;

	void IconManager::Init()
	{
		if (s_Instance == nullptr) {
			s_Instance = new IconManager();
		}
	}

	void IconManager::Shutdown()
	{
		if (s_Instance != nullptr) {
			delete s_Instance;
			s_Instance = nullptr;
		}
	}

	GameSmith::Ref<GameSmith::Texture2D> IconManager::GetIcon(std::string fileExtention)
	{
		if (m_IconMap.contains(fileExtention)) {
			return m_IconMap.find(fileExtention)->second.assetRef->GetTexture();
		}
		else {
			FindIcon(fileExtention);

			if (m_IconMap.contains(fileExtention)) {
				return m_IconMap.find(fileExtention)->second.assetRef->GetTexture();
			}

			return GameSmith::Ref<GameSmith::Texture2D>();
		}
	}

	const GameSmith::ImGuiTextureSpace* IconManager::GetImGuiIcon(std::string fileExtention)
	{
		if (m_IconMap.contains(fileExtention)) {
			return m_IconMap.find(fileExtention)->second.imguiRef;
		}
		else {
			FindIcon(fileExtention);

			if (m_IconMap.contains(fileExtention)) {
				return m_IconMap.find(fileExtention)->second.imguiRef;
			}

			return nullptr;
		}
	}

	void IconManager::FindIcon(std::string fileExtention)
	{
		auto assetManager = GameSmith::AssetManager::GetInstance();
		auto iconPath = FindFileWithPrefix("Icons", fileExtention);
		if (iconPath != "") {
			const auto assetID = assetManager->GetAssetID(iconPath);
			auto icon = assetManager->GetResource<GameSmith::TextureAsset>(assetID);
			auto imGUITex = GameSmith::Application::Get().GetImGuiInstance()->GenerateTextureSpace(icon->GetTexture());
			m_IconMap.insert({ fileExtention, {imGUITex, icon } });
			return;
		}
	}
};