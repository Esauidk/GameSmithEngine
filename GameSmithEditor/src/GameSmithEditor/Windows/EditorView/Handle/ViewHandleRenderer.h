#pragma once
#include "ViewHandle.h"
#include <vector>
#include <string>
#include "GameSmithEditor/Core/EditorCoreLayer.h"
#include "GameSmithEditor/Windows/EditorView/ViewState.h"

namespace GameSmithEditor {
	class ViewHandleRenderer {
	public:
		ViewHandleRenderer() {
			EditorCoreLayer::GetInstance()->GetSelectedGameObjectDispatcher().AddListener(
				[this](SelectedGameObjectEvent& evn) {
					m_Obj = evn.GetGameObject();
					m_UpdateHandle = true;

					return false;
				}, false
			);
		};

		void Update(float dt);
		void DrawHandleMenu();
		void OnImGuiRender();
		void SetTargetScreen(GameSmith::Ref<GameSmith::RenderTexture> texture);
		void SetCamera(const GameSmith::Camera* camera) { m_Camera = camera; }
		void SetViewState(const ViewState* state) { m_State = state; }
	private:
		std::vector<std::string> m_HandleTypes;
		bool m_UpdateHandle = false;

		GameSmith::Connection<GameSmith::GameObject> m_Obj;
		GameSmith::Ref<IViewHandle> m_Handle;
		const ViewState* m_State = nullptr;
		GameSmith::Ref<GameSmith::RenderTexture> m_TargetScreen;
		const GameSmith::Camera* m_Camera = nullptr;
	};
};