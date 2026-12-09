#include "gepch.h"
#include "DirectX12Resource.h"

#include "GameSmithEngine/Rendering/DirectX12/DirectX12Core.h"
#include "GameSmithEngine/Rendering/DirectX12/Resources/Util/DirectX12BarrierWrapper.h"
#include "GameSmithEngine/Rendering/DirectX12/HeapStructures/DirectX12DescriptorLoaderHeapManager.h"

namespace GameSmith {
	DirectX12Resource::DirectX12Resource(ComPtr<ID3D12Resource> inResource, D3D12_RESOURCE_STATES initialState)
	{
		m_Resource = inResource;
		m_CurrentState = initialState;
		m_LastState = initialState;
		m_StateTracker.Init(initialState, m_Resource.Get());
	}

	DirectX12BarrierTracker& DirectX12Resource::GetResourceStateTracker()
	{
		return m_StateTracker;
	}

	bool DirectX12Resource::TransitionBarrier(D3D12_RESOURCE_STATES nextState, DirectX12CommandContextBase* context)
	{
		if (m_CurrentState != nextState) {
			auto& core = DirectX12Core::GetCore();
			DirectX12BarrierWrapper barrier(
				CD3DX12_RESOURCE_BARRIER::Transition(
					m_Resource.Get(),
					m_CurrentState,
					nextState
				),
				m_Resource
			);

			context->InsertBarrier(barrier);
			m_LastState = m_CurrentState;
			m_CurrentState = nextState;

			return true;
		}

		return false;
	}

	void DirectX12Resource::UndoTransition(DirectX12CommandContextBase* context)
	{
		TransitionBarrier(m_LastState, context);
	}

	void DirectX12Resource::CreateResourceView(const ResourceViewType viewType, DirectX12LoaderDescriptor descriptor)
	{
		auto& core = DirectX12Core::GetCore();
		auto pDevice = core.GetDevice();
		switch (viewType) {
		case ResourceViewType::RTV:
			pDevice->CreateRenderTargetView(m_Resource.Get(), nullptr, static_cast<D3D12_CPU_DESCRIPTOR_HANDLE>(descriptor));
			break;
		case ResourceViewType::SRV:
			pDevice->CreateShaderResourceView(m_Resource.Get(), nullptr, static_cast<D3D12_CPU_DESCRIPTOR_HANDLE>(descriptor));
			break;
		case ResourceViewType::UAV:
			pDevice->CreateUnorderedAccessView(m_Resource.Get(), nullptr, nullptr, static_cast<D3D12_CPU_DESCRIPTOR_HANDLE>(descriptor));
			break;
		case ResourceViewType::DSV:
			pDevice->CreateDepthStencilView(m_Resource.Get(), nullptr, static_cast<D3D12_CPU_DESCRIPTOR_HANDLE>(descriptor));
			break;
		default:
			GE_CORE_ASSERT(false, "Invalid view type");
			break;
		}
	}

	void DirectX12Resource::GenerateConstantBufferView(UINT size, DirectX12LoaderDescriptor descriptor)
	{
		D3D12_CONSTANT_BUFFER_VIEW_DESC desc;
		desc.BufferLocation = m_Resource->GetGPUVirtualAddress();
		desc.SizeInBytes = size;

		DirectX12Core::GetCore().GetDevice()->CreateConstantBufferView(&desc, static_cast<D3D12_CPU_DESCRIPTOR_HANDLE>(descriptor));
	}

	DirectX12VertexBufferView DirectX12Resource::GenerateVertexBufferView(UINT stride, UINT size)
	{
		DirectX12VertexBufferView view;
		view.BufferLocation = m_Resource->GetGPUVirtualAddress();
		view.SizeInBytes = size;
		view.StrideInBytes = stride;
		return view;
	}

	DirectX12IndexBufferView DirectX12Resource::GenerateIndexBufferView(UINT size)
	{
		DirectX12IndexBufferView view;
		view.BufferLocation = m_Resource->GetGPUVirtualAddress();
		view.SizeInBytes = size;
		view.Format = DXGI_FORMAT_R32_UINT;

		return view;
	}
};