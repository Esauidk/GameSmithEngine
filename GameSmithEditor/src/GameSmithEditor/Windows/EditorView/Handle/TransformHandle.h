#pragma once

#include "ViewHandle.h"

namespace GameSmithEditor {
	class TransformHandle : public IViewHandle {
	public:
		TransformHandle();
		void SetObject(GameSmith::Connection<GameSmith::GameObject> obj) override;
		void DrawHandle(const ViewState* state) override;
		void OnImGuiRender() override;
	private:
		bool IsMouseOverHandle(const glm::vec2 mousePos, const glm::vec2 handlePos);
	private:
		GameSmith::Connection<GameSmith::GameObject> m_Object;

		GameSmith::Ref<GameSmith::Mesh> m_CubeMesh;

		GameSmith::Transform m_Origin;
		GameSmith::Transform m_xAxisTranslate;
		GameSmith::Ref<GameSmith::Material> xMatInstance;

		GameSmith::Transform m_yAxisTranslate;
		GameSmith::Ref<GameSmith::Material> yMatInstance;

		GameSmith::Transform m_zAxisTranslate;
		GameSmith::Ref<GameSmith::Material> zMatInstance;

		// Intersection data for mouse picking
		bool m_CapturedInitialHitPoint = false;
		bool m_isDragging = false;

		glm::vec3 m_InitialHitPoint;
		glm::vec3 m_PlaneNormal;
		glm::vec3 m_InitialObjectPosition;
		glm::vec3 m_AxisDirection;
		glm::vec3 m_AxisPosition;
	};
};