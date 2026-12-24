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
		float ndcX = ((2.0f * screenPos.x) / m_Width) - 1.0f;
		float ndcY = 1.0f - ((2.0f * screenPos.y) / m_Height);

		
		// Calculate the world position at the near and far planes using the inverse of the view-projection matrix
		auto nearWorldPos = glm::inverse(m_VP) * glm::vec4(ndcX, ndcY, 0, 1.0f);
		auto farWorldPos = glm::inverse(m_VP) * glm::vec4(ndcX, ndcY, 1, 1.0f);
		auto nearWorldPosNorm = nearWorldPos / nearWorldPos.w;
		auto farWorldPosNorm = farWorldPos / farWorldPos.w;

		// Interpolate between the near and far world positions based on the depth value (screenPos.z)
		float t = (screenPos.z - m_ZNear) / (m_ZFar - m_ZNear);
		return glm::mix(nearWorldPosNorm, farWorldPosNorm, t);
	}

	void Camera::UpdateMatrix()
	{
		glm::mat4 transform = m_Transform.GetModelMatrix();
		m_View = glm::inverse(transform);
		m_VP = m_Projection * m_View;
	}
};