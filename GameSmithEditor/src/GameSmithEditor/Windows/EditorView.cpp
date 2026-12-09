#include "EditorView.h"
#include "imgui.h"

namespace GameSmithEditor {
	REGISTER_WINDOW_DEFAULT_CALLBACK(Windows_EditorView, EditorView);

	EditorView::EditorView() : EditorWindow("Editor View") {
		auto& app = GameSmith::Application::Get();
		m_ImGuiLayer = app.GetImGuiInstance();

		auto renderManager = GameSmith::RenderingManager::GetInstance();
		if (m_State.editorTexture == nullptr) {
			float color[4] = { 0.07f, 0.0f, 0.12f, 1.0f };
			m_ViewportSize = glm::vec2(ImGui::GetWindowHeight(), ImGui::GetWindowWidth());

			m_State.editorTexture = renderManager->GetRenderAPI()->CreateRenderTexture(m_ViewportSize.x, m_ViewportSize.y, color, "Editor View");
			GameSmith::RegisterEvent<GameSmith::WindowResizeEvent>(&GameSmith::Window::s_Resized, GE_BIND_EVENT_FN(GameSmith::RenderTexture::WindowResized, m_State.editorTexture.get()), false);
			m_PerpCamera = GameSmith::PerspectiveCamera(m_ViewportSize.x, m_ViewportSize.y, glm::radians(60.0f), 0.2f, 500.0f);
			m_PerpCamera.GetTransform().SetPosition(glm::vec3(0, 0, 0));

			m_State.cam = &m_PerpCamera;
			m_ViewHandleRenderer.SetViewState(&m_State);
			m_ViewHandleRenderer.SetTargetScreen(m_State.editorTexture);
			m_ViewHandleRenderer.SetCamera(&m_PerpCamera);
		}
		
		m_EditorViewHandle = m_ImGuiLayer->GenerateTextureSpace(m_State.editorTexture);
	}

	void EditorView::OnImGuiRender()
	{
		if (ImGui::Begin("Editor View", &m_Open, ImGuiWindowFlags_MenuBar)) {
			if (ImGui::BeginMenuBar()) {
				if (ImGui::BeginMenu("Handles")) {
					m_ViewHandleRenderer.DrawHandleMenu();
					ImGui::EndMenu();
				}
				ImGui::EndMenuBar();
			}

			m_ViewHandleRenderer.OnImGuiRender();

			auto windowPos = ImGui::GetCursorScreenPos();
			auto mousePos = ImGui::GetMousePos();

			ImVec2 avail = ImGui::GetContentRegionAvail();
			auto curViewportSize = glm::vec2(avail.x, avail.y);

			ImTextureRef texRef = ImTextureRef((ImTextureID)m_EditorViewHandle->gpuSpot);
			ImGui::Image(texRef, ImVec2(curViewportSize.x, curViewportSize.y));

			if (ImGui::IsWindowFocused()) {
				m_Dragging = ImGui::IsMouseDragging(ImGuiMouseButton_::ImGuiMouseButton_Middle);
				if (m_Dragging) {
					const ImVec2 drag = ImGui::GetMouseDragDelta(ImGuiMouseButton_::ImGuiMouseButton_Middle);
					m_DragDir = glm::vec2(drag.x, drag.y);
					GE_APP_INFO("DRAGGING: ({0}, {1})", drag.x, drag.y);
				}

				m_State.mousePos = glm::vec2(mousePos.x, mousePos.y) - glm::vec2(windowPos.x, windowPos.y);
			}

			if (m_ViewportSize != curViewportSize) {
				m_ViewportSize = curViewportSize;
				m_ViewportResize = true;
			}
		}

		ImGui::End();
	}

	void EditorView::OnUpdate(float dt)
	{
		if (!m_Open) {
			CloseWindow();
		}

		if (m_ViewportResize) {
			auto renderManager = GameSmith::RenderingManager::GetInstance();
			renderManager->GetRenderAPI()->ResizeRenderTexture(m_State.editorTexture, static_cast<unsigned int>(m_ViewportSize.x), static_cast<unsigned int>(m_ViewportSize.y));
			m_ImGuiLayer->RefreshTextureSpace(m_State.editorTexture, m_EditorViewHandle);
			m_PerpCamera.SetWidth(m_ViewportSize.x);
			m_PerpCamera.SetHeight(m_ViewportSize.y);
			m_ViewportResize = false;
		}

		auto entityPreparer = GameSmith::EntityRenderPreparer::GetInstance();
		GameSmith::RenderableCamera renderCam;
		renderCam.cam = &m_PerpCamera;
		renderCam.targetTex = m_State.editorTexture;
		entityPreparer->AddAdditionalCamera(renderCam);

		auto renderManager = GameSmith::RenderingManager::GetInstance();
		renderManager->BeginScene(&m_PerpCamera, nullptr);
		m_ViewHandleRenderer.Update(dt);
		renderManager->EndScene();

//		if (m_Dragging) {
//			auto& perCamTrans = m_PerpCamera.GetTransform();
//			glm::vec3 curPosition = perCamTrans.GetPosition();
//			glm::vec2 camChange = m_DragDir * m_DragSensitivity * dt;
//
//			glm::vec3 newPosition = glm::vec3(curPosition.x + camChange.x, curPosition.y + camChange.y, curPosition.z);
//			perCamTrans.SetPosition(newPosition);
//		}

		renderManager->SetForClear(m_State.editorTexture);
	}
};