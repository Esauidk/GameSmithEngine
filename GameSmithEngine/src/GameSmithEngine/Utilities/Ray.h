#pragma once
#include "GameSmithEngine/Core/Core.h"
#include <glm/glm.hpp>

namespace GameSmith {
	// A Ray is a mathematical representation of a line in 3D space
	// It is defined by an origin point and a direction vector
	// The direction vector is normalized to ensure consistent behavior
	class GE_API Ray
	{
	public:
		Ray(const glm::vec3& origin, const glm::vec3& direction)
			: m_Origin(origin), m_Direction(glm::normalize(direction)) {
		}
		inline const glm::vec3& GetOrigin() const { return m_Origin; }
		inline const glm::vec3& GetDirection() const { return m_Direction; }
	private:
		glm::vec3 m_Origin;
		glm::vec3 m_Direction;
	};
};