#pragma once
#include "GameSmithEngine.h"
#include "GameSmithEditor/Windows/EditorView/ViewState.h"

namespace GameSmithEditor {
	class IViewHandle {
	public:
		virtual void SetObject(GameSmith::Connection<GameSmith::GameObject> obj) = 0;
		virtual void DrawHandle(const ViewState* state) = 0;
		virtual void OnImGuiRender() = 0;
	};
};