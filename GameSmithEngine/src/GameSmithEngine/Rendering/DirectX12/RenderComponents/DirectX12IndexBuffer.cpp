#include "gepch.h"
#include "DirectX12IndexBuffer.h"

namespace GameSmith {
	DirectX12IndexBuffer::DirectX12IndexBuffer(unsigned int* buffer, unsigned int count) : m_Buffer(Scope<DirectX12DedicatedBuffer<unsigned int>>(new DirectX12DedicatedBuffer<unsigned int>(buffer, count, "Index Buffer"))), m_Count(count) {}

	D3D12_INDEX_BUFFER_VIEW DirectX12IndexBuffer::GenerateView()
	{
		auto& core = DirectX12Core::GetCore();
		m_Buffer->SetUploadGPUBlock();
		m_Buffer->GetResource()->TransitionBarrier(D3D12_RESOURCE_STATE_INDEX_BUFFER, core.GetDirectCommandContext());
		core.GetDirectCommandContext()->FinalizeResourceBarriers();

		DirectX12IndexBufferView view = m_Buffer->GetResource()->GenerateIndexBufferView(m_Buffer->GetSize());
		return view;
	}

	UINT DirectX12IndexBuffer::GetCount()
	{
		return m_Count;
	}
};
