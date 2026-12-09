#pragma once
#include "GameSmithEngine/Core/Core.h"
#include "DestroySensitive.h"


namespace GameSmith {
	// INTERFACE
	// A Buffer that holds Vertex information meant to be sent to a Render API pipeline
	class VertexBuffer : public DestroySensitive
	{
		virtual void UpdateData(BYTE* data, unsigned int size) = 0;
	};
};


