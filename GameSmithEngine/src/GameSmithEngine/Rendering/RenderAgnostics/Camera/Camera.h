#pragma once
#include "GameSmithEngine/EntitySystem/Transform.h"
#include <GameSmithEngine/Core/Core.h>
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

		glm::vec2 WorldToScreen(const glm::vec3& worldPos) const;
		glm::vec3 ScreenToWorld(const glm::vec3& screenPos) const;
	protected:
		void UpdateMatrix();
	protected:
		glm::mat4 m_Projection;
		float m_Width;
		float m_Height;
	private:
		glm::mat4 m_VP;
		glm::mat4 m_View;
		Transform m_Transform;
	};
};


