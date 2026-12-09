#pragma once
#include "DestroySensitive.h"
namespace GameSmith {
	class GraphicsPipelineStateObject : public DestroySensitive {
	public:
		virtual ~GraphicsPipelineStateObject() = default;
	};
};
