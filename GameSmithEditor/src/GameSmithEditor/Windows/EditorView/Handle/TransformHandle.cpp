#include "TransformHandle.h"
#include "GameSmithEngine.h"
#include "HandleRegistry.h"
#include "GameSmithEditor/Utils/EditorResources.h"

#include <imgui.h>

#define HANDLE_OFFSET 0.3f
#define HANDLE_SCALE 0.1f
#define HADNLE_HOVER_SCALE 1.5f

#define MOUSE_OVER_HANDLE_THRESHOLD 10.0f

namespace GameSmithEditor {
	GE_EDITOR_REGISTERHANDLE(TransformHandle);

	TransformHandle::TransformHandle()
	{
		m_xAxisTranslate.SetCoordinateFrame(&m_Origin);
		m_yAxisTranslate.SetCoordinateFrame(&m_Origin);
		m_zAxisTranslate.SetCoordinateFrame(&m_Origin);

		m_xAxisTranslate.SetPosition(glm::vec3(HANDLE_OFFSET, 0.0f, 0.0f));
		m_xAxisTranslate.SetScale(glm::vec3(HANDLE_SCALE, HANDLE_SCALE, HANDLE_SCALE));
		m_yAxisTranslate.SetPosition(glm::vec3(0.0f, HANDLE_OFFSET, 0.0f));
		m_yAxisTranslate.SetScale(glm::vec3(HANDLE_SCALE, HANDLE_SCALE, HANDLE_SCALE));
		m_zAxisTranslate.SetPosition(glm::vec3(0.0f, 0.0f, HANDLE_OFFSET));
		m_zAxisTranslate.SetScale(glm::vec3(HANDLE_SCALE, HANDLE_SCALE, HANDLE_SCALE));

		m_CubeMesh = GameSmith::CreateCube();


		std::string matPath = ResolveEditorResourceFile(BUILT_IN_MATERIAL_FLAT_COLOR);

		auto assetManager = GameSmith::AssetManager::GetInstance();
		auto matID = assetManager->GetAssetID(matPath);
		auto material = assetManager->GetResource<GameSmith::MaterialAsset>(matID);

		xMatInstance = material->CreateInstance();
		yMatInstance = material->CreateInstance();
		zMatInstance = material->CreateInstance();

		auto xcolor = glm::vec3(1.0f, 0.0f, 0.0f);
		xMatInstance->GetParameter<GameSmith::Float3Container>("color")->SetData(xcolor);
		auto ycolor = glm::vec3(0.0f, 1.0f, 0.0f);
		yMatInstance->GetParameter<GameSmith::Float3Container>("color")->SetData(ycolor);
		auto zcolor = glm::vec3(0.0f, 0.0f, 1.0f);
		zMatInstance->GetParameter<GameSmith::Float3Container>("color")->SetData(zcolor);
	}

	void TransformHandle::SetObject(GameSmith::Connection<GameSmith::GameObject> obj) {
		m_Object = obj;
	}

	void TransformHandle::DrawHandle(const ViewState* state) {
		if (m_Object.expired()) {
			return;
		}
		// Steps:
		// 1. Define a backed in vertex and pixel shader for all handles (refer to EngineShadersBuiltIn.cpp)
		// 2. Create a cube mesh for the handle (as a test)
		// 3. Render the cube mesh using the handle shader and the provided render texture
		// 4. Ensure that the cube mesh is transformed based on the GameObject's transform (position, rotation, scale)
		// Later : Implement gizmo functionality for translation, rotation, and scaling of the GameObject using the handle.
		auto objectTransform = m_Object.lock()->GetTransform().lock();
		m_Origin.SetPosition(objectTransform->GetPosition());
		auto renderManager = GameSmith::RenderingManager::GetInstance();

		renderManager->GetRenderAPI()->SetRenderTexture(state->editorTexture, 0);
		
		auto xScreenPos = state->cam->WorldToScreen(m_xAxisTranslate.GetPosition());
		auto yScreenPos = state->cam->WorldToScreen(m_yAxisTranslate.GetPosition());
		auto zScreenPos = state->cam->WorldToScreen(m_zAxisTranslate.GetPosition());

		auto xAxisScale = m_xAxisTranslate.GetScale();
		auto yAxisScale = m_yAxisTranslate.GetScale();
		auto zAxisScale = m_zAxisTranslate.GetScale();
		
		if (IsMouseOverHandle(state->mousePos, xScreenPos)) {
			m_xAxisTranslate.SetScale(xAxisScale * 1.5f);

			if (GameSmith::Input::IsMouseButtonPressed(GE_LEFT_MBUTTON)) {
				if (!m_isDragging) {
					m_isDragging = true;
					m_AxisDirection = glm::vec3(1.0f, 0.0f, 0.0f);
					m_AxisPosition = m_xAxisTranslate.GetPosition();
				}
			}
		}

		if (IsMouseOverHandle(state->mousePos, yScreenPos)) {
			m_yAxisTranslate.SetScale(yAxisScale * 1.5f);

			if (GameSmith::Input::IsMouseButtonPressed(GE_LEFT_MBUTTON)) {
				if (!m_isDragging) {
					m_isDragging = true;
					m_AxisDirection = glm::vec3(0.0f, 1.0f, 0.0f);
					m_AxisPosition = m_yAxisTranslate.GetPosition();
				}
			}
		
		}

		if (IsMouseOverHandle(state->mousePos, zScreenPos)) {
			m_zAxisTranslate.SetScale(zAxisScale * 1.5f);

			if (GameSmith::Input::IsMouseButtonPressed(GE_LEFT_MBUTTON)) {
				if (!m_isDragging) {
					m_isDragging = true;
					m_AxisDirection = glm::vec3(0.0f, 0.0f, 1.0f);
					m_AxisPosition = m_zAxisTranslate.GetPosition();
				}
			}
		}

		if (m_isDragging) {
			if (!m_CapturedInitialHitPoint) {
				m_CapturedInitialHitPoint = true;

				// Calculate the plane normal for the X axis handle based on the camera's position and the handle's position
				m_InitialObjectPosition = m_Origin.GetPosition();
				auto camWorld = state->cam->GetTransform().GetPosition();

				// Vector math to determine the plane normal for the X axis handle
				auto camToHandle = m_AxisPosition - camWorld;
				auto camToHandleNorm = glm::normalize(camToHandle);
				auto plane = glm::normalize(glm::cross(camToHandle, m_AxisDirection));
				m_PlaneNormal = glm::normalize(glm::cross(plane, m_AxisDirection));

				// Calculate the direction of the mouse ray in world space
				auto ray = state->cam->CalculateRayFromScreenPos(state->mousePos);
				auto hitTime = glm::dot(camToHandle, m_PlaneNormal) / glm::dot(ray.GetDirection(), m_PlaneNormal);
				m_InitialHitPoint = ray.GetOrigin() + ray.GetDirection() * hitTime;
			}


			if (!GameSmith::Input::IsMouseButtonPressed(GE_LEFT_MBUTTON)) {
				m_isDragging = false;
				m_CapturedInitialHitPoint = false;
				GE_APP_INFO("TransformHandle: Dragging Stopped.");
			}
			else { 
				// Calculate the direction of the mouse ray in world space
				auto ray = state->cam->CalculateRayFromScreenPos(state->mousePos);

				auto denominator = glm::dot(ray.GetDirection(), m_PlaneNormal);
				if (glm::abs(denominator) < 1e-6f) {
					// The ray is parallel to the plane, so we can't compute an intersection point.
					// Handle this case appropriately (e.g., ignore the drag or provide feedback to the user).
					GE_APP_WARN("TransformHandle: Mouse ray is parallel to the dragging plane.");
				}

				auto camWorld = state->cam->GetTransform().GetPosition();
				auto hitTime = glm::dot((m_InitialHitPoint - camWorld), m_PlaneNormal) / denominator;

				if (hitTime < 0) {
					// The intersection point is behind the camera, so we can't compute a valid intersection point.
					// Handle this case appropriately (e.g., ignore the drag or provide feedback to the user).
					GE_APP_WARN("TransformHandle: Intersection point is behind the camera.");
				}

				auto hitPoint = ray.GetOrigin() + ray.GetDirection() * hitTime;
				auto delta = glm::dot(hitPoint - m_InitialHitPoint, m_AxisDirection);
				if (glm::abs(delta) > 1) {
					GE_APP_INFO("TransformHandle: Dragging delta: " + std::to_string(delta));
				}
				objectTransform->SetPosition(m_InitialObjectPosition + m_AxisDirection * delta);
			}
		}


		for (unsigned int i = 0; i < m_CubeMesh->GetSubMeshSize(); ++i) {
			renderManager->Submit(m_CubeMesh->GetVertexBuffer(), m_CubeMesh->GetIndexBuffer(i).m_Index, xMatInstance, m_xAxisTranslate);
		}

		for (unsigned int i = 0; i < m_CubeMesh->GetSubMeshSize(); ++i) {
			renderManager->Submit(m_CubeMesh->GetVertexBuffer(), m_CubeMesh->GetIndexBuffer(i).m_Index, yMatInstance, m_yAxisTranslate);
		}

		for (unsigned int i = 0; i < m_CubeMesh->GetSubMeshSize(); ++i) {
			renderManager->Submit(m_CubeMesh->GetVertexBuffer(), m_CubeMesh->GetIndexBuffer(i).m_Index, zMatInstance, m_zAxisTranslate);
		}

		m_xAxisTranslate.SetScale(xAxisScale);
		m_yAxisTranslate.SetScale(yAxisScale);
		m_zAxisTranslate.SetScale(zAxisScale);


		renderManager->GetRenderAPI()->SetRenderTexture(renderManager->GetTextureForFrame(), 0);
	}

	void TransformHandle::OnImGuiRender() {
#ifdef GE_EDITOR_DEBUG
		if (ImGui::Begin("Transform Handle")) {
			auto xPos = m_xAxisTranslate.GetLocalPosition();
			auto xScale = m_xAxisTranslate.GetLocalScale();

			auto yPos = m_yAxisTranslate.GetLocalPosition();
			auto yScale = m_yAxisTranslate.GetLocalScale();

			auto zPos = m_zAxisTranslate.GetLocalPosition();
			auto zScale = m_zAxisTranslate.GetLocalScale();

			ImGui::DragFloat3("X Axis Position", glm::value_ptr(xPos), 0.1f);
			ImGui::DragFloat3("Y Axis Position", glm::value_ptr(yPos), 0.1f);
			ImGui::DragFloat3("Z Axis Position", glm::value_ptr(zPos), 0.1f);

			ImGui::DragFloat3("X Axis Scale", glm::value_ptr(xScale), 0.1f);
			ImGui::DragFloat3("Y Axis Scale", glm::value_ptr(yScale), 0.1f);
			ImGui::DragFloat3("Z Axis Scale", glm::value_ptr(zScale), 0.1f);

			m_xAxisTranslate.SetPosition(xPos);
			m_yAxisTranslate.SetPosition(yPos);
			m_zAxisTranslate.SetPosition(zPos);

			m_xAxisTranslate.SetScale(xScale);
			m_yAxisTranslate.SetScale(yScale);
			m_zAxisTranslate.SetScale(zScale);
			GE_APP_INFO("TransformHandle: Rendering ImGui.");
		}
		ImGui::End();
#endif
	}

	bool TransformHandle::IsMouseOverHandle(const glm::vec2 mousePos, const glm::vec2 handlePos)
	{
		if (mousePos.x >= handlePos.x - MOUSE_OVER_HANDLE_THRESHOLD && mousePos.x <= handlePos.x + MOUSE_OVER_HANDLE_THRESHOLD &&
			mousePos.y >= handlePos.y - MOUSE_OVER_HANDLE_THRESHOLD && mousePos.y <= handlePos.y + MOUSE_OVER_HANDLE_THRESHOLD) {
			return true;
		}

		return false;
	}
};