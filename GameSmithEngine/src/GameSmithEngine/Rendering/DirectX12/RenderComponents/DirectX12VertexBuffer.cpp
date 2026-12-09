#include "gepch.h"
#include "DirectX12VertexBuffer.h"

#include "GameSmithEngine/Core/Log.h"

namespace GameSmith {
	D3D12_VERTEX_BUFFER_VIEW DirectX12VertexBuffer::GenerateView()
	{
		auto& core = DirectX12Core::GetCore();
		m_Buffer->SetUploadGPUBlock();
		m_Buffer->GetResource()->TransitionBarrier(D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER, core.GetDirectCommandContext());
		core.GetDirectCommandContext()->FinalizeResourceBarriers();

		DirectX12VertexBufferView view = m_Buffer->GetResource()->GenerateVertexBufferView(m_VertexByteSize, m_Buffer->GetSize());
		return view;
	}

	void DirectX12VertexBuffer::UpdateData(BYTE* data, unsigned int size)
	{
		GE_CORE_ERROR("VertexBuffer: updating data not currently supported");
	}
};