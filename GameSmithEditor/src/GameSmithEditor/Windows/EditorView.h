#pragma once
#include "GameSmithEngine.h"
#include "EditorWindow.h"
#include "EditorView/Handle/ViewHandleRenderer.h"
#include "EditorView/ViewState.h"

#define DEFAULT_SENSITIVITY 1
namespace GameSmithEditor {
	class EditorView : public EditorWindow {
	public:
		EditorView();
		void OnImGuiRender() override;
		void OnUpdate(float dt) override;
	private:
		GameSmith::ImGuiLayer* m_ImGuiLayer = nullptr;
		GameSmith::PerspectiveCamera m_PerpCamera;
		GameSmith::OrthoCamera m_OrthoCamera;
		ViewState m_State;

		const GameSmith::ImGuiTextureSpace* m_EditorViewHandle;
		bool m_Open = true;

		glm::vec2 m_ViewportSize;
		bool m_ViewportResize = false;

		bool m_Dragging;
		glm::vec2 m_DragDir;

		float m_DragSensitivity = DEFAULT_SENSITIVITY;
		ViewHandleRenderer m_ViewHandleRenderer;
	};
};
