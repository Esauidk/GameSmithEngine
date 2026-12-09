#include "gepch.h"
#include "ViewHandleRenderer.h"
#include <imgui.h>
#include "HandleRegistry.h"

namespace GameSmithEditor {
	void ViewHandleRenderer::Update(float dt)
	{
		m_HandleTypes.clear();
		HandleFactory::GetInstance()->GetRegisteredKeys(&m_HandleTypes);

		if (m_Handle != nullptr && m_State != nullptr) {
			if (m_UpdateHandle && !m_Obj.expired()) {
				m_Handle->SetObject(m_Obj);
				m_UpdateHandle = false;
			}
			m_Handle->DrawHandle(m_State);
		}
	}

	void ViewHandleRenderer::DrawHandleMenu()
	{
		for (const auto& handleType : m_HandleTypes) {
			if (ImGui::MenuItem(handleType.c_str())) {
				m_Handle = HandleFactory::GetInstance()->Create(GameSmith::PassKey<ViewHandleRenderer>{}, handleType);
			}
		}
	}

	void ViewHandleRenderer::OnImGuiRender()
	{
		if (m_Handle != nullptr) {
			m_Handle->OnImGuiRender();
		}
	}

	void ViewHandleRenderer::SetTargetScreen(GameSmith::Ref<GameSmith::RenderTexture> texture)
	{
		m_TargetScreen = texture;
	}
};