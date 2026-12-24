#pragma once
#include "GameSmithEngine/EntitySystem/Transform.h"
#include <GameSmithEngine/Core/Core.h>
#include <GameSmithEngine/Utilities/Ray.h>
namespace GameSmith {

	// An abstract representation of a Camera in 3D space
	// Takes care of computing transformation matricies related to a camera (View-Projection Matrix)

	// Note: Camera base class does not compute any special projection matrix, inheritors hold the responsibility of setting the projection matrix
	class GE_API Camera
	{
	public:
		Camera();
		virtual ~Camera() = default;
		inline Transform& GetTransform() { return m_Transform; }
		inline glm::mat4 GetMatrix() { UpdateMatrix();  return m_VP; }
		
		float GetScreenWidth() const { return m_Width; }
		float GetScreenHeight() const { return m_Height; }
		float GetNearPlane() const { return m_ZNear; }
		float GetFarPlane() const { return m_ZFar; }

		glm::vec2 WorldToScreen(const glm::vec3& worldPos) const;
		glm::vec3 ScreenToWorld(const glm::vec3& screenPos) const;

		Ray CalculateRayFromScreenPos(const glm::vec2& screenPos) const {
			auto nearWorldPos = ScreenToWorld(glm::vec3(screenPos, m_ZNear));
			auto farWorldPos = ScreenToWorld(glm::vec3(screenPos, m_ZFar));
			auto direction = glm::normalize(farWorldPos - nearWorldPos);
			return Ray(nearWorldPos, direction);
		}

	protected:
		void UpdateMatrix();
	protected:
		glm::mat4 m_Projection;
		float m_Width;
		float m_Height;
		float m_ZNear;
		float m_ZFar;
	private:
		glm::mat4 m_VP;
		glm::mat4 m_View;
		Transform m_Transform;
	};
};


