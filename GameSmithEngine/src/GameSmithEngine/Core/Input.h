#pragma once
#include "GameSmithEngine/Core/Core.h"
#include <glm/glm.hpp>

namespace GameSmith {
	// ABSTRACT CLASS
	// This class lets you poll for inputs
	// Implementors of this class need to implement protected methods according to their platforms
	class GE_API Input {
	public:
		inline static bool IsKeyPressed(int keycode) { return m_Instance->IsKeyPressedImpl(keycode); }

		inline static bool IsMouseButtonPressed(int button) { return m_Instance->IsMouseButtonPressedImpl(button); }
		inline static float GetMouseX() { return m_Instance->GetMouseXImpl(); }
		inline static float GetMouseY() { return m_Instance->GetMouseYImpl(); }
		inline static glm::vec2 GetMousePos() { 
			auto [x, y] = m_Instance->GetMousePosImpl();
			return glm::vec2(x, y);
		}
	protected:
		virtual bool IsKeyPressedImpl(int keycode) = 0;
		virtual bool IsMouseButtonPressedImpl(int button) = 0;
		virtual float GetMouseXImpl() = 0;
		virtual float GetMouseYImpl() = 0;
		virtual std::pair<float, float> GetMousePosImpl() = 0;
	private:
		static Input* m_Instance;
	};
};