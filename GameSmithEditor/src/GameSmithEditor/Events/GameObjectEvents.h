#pragma once

#include "GameSmithEngine.h"

namespace GameSmithEditor {
	class SelectedGameObjectEvent : public GameSmith::Event {
	public:
		SelectedGameObjectEvent(GameSmith::Connection<GameSmith::GameObject> obj) : m_Object(obj) {}
		GameSmith::Connection<GameSmith::GameObject> GetGameObject() const { return m_Object; }
		EVENT_TYPE(MISCELLENIOUS)
	protected:
		CATEGORY_TYPE(GameSmith::EventCategory::APP_EVENT)
	private:
		GameSmith::Connection<GameSmith::GameObject> m_Object;
	};
}