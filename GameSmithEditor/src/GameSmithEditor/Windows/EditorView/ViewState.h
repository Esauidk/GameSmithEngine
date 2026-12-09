#pragma once
#include "GameSmithEngine.h"

namespace GameSmithEditor {
	struct ViewState {
		const GameSmith::Camera* cam;
		glm::vec2 mousePos;
		GameSmith::Ref<GameSmith::RenderTexture> editorTexture;
	};
};