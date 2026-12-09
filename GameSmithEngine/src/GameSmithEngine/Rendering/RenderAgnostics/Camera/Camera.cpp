#include "gepch.h"
#include "Camera.h"

namespace GameSmith {
	Camera::Camera() {
		UpdateMatrix();
	}

	glm::vec2 Camera::WorldToScreen(const glm::vec3& worldPos) const
	{
		auto clipPos = m_VP * glm::vec4(worldPos, 1.0f);
		auto clipPosNorm = clipPos / clipPos.w;

		float x = (clipPosNorm.x + 1.0f) * 0.5f * m_Width;
		float y = (1.0f - clipPosNorm.y) * 0.5f * m_Height;

		return glm::vec2(x, y);
	}

	glm::vec3 Camera::ScreenToWorld(const glm::vec3& screenPos) const
	{
		auto worldPos = glm::inverse(m_VP) * glm::vec4(screenPos, 1.0f);
		return worldPos / worldPos.w;
	}

	void Camera::UpdateMatrix()
	{
		glm::mat4 transform = m_Transform.GetModelMatrix();
		m_View = glm::inverse(transform);
		m_VP = m_Projection * m_View;
	}
};