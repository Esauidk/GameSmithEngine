#pragma once
#include "GameSmithEngine/Rendering/DirectX12/Resources/Util/DirectX12BarrierTracker.h"
#include "GameSmithEngine/Rendering/DirectX12/Resources/DirectX12Views.h"
#include <wrl.h>
#include <d3d12.h>

using Microsoft::WRL::ComPtr;

enum D3D12_RESOURCE_STATES;

namespace GameSmith {
	struct DirectX12LoaderDescriptor;

	enum class ResourceViewType {
		RTV,
		SRV,
		UAV,
		DSV
	};

	class DirectX12Resource {
	public:
		DirectX12Resource(ComPtr<ID3D12Resource> inResource, D3D12_RESOURCE_STATES initialState);
		DirectX12BarrierTracker& GetResourceStateTracker();
		ID3D12Resource* GetResource() { return m_Resource.Get(); }

		void AssumeState(D3D12_RESOURCE_STATES newCurrentState) { m_LastState = m_CurrentState;  m_CurrentState = newCurrentState; }
		bool TransitionBarrier(D3D12_RESOURCE_STATES nextState, DirectX12CommandContextBase* context);
		void UndoTransition(DirectX12CommandContextBase* context);

		void CreateResourceView(const ResourceViewType viewType, DirectX12LoaderDescriptor descriptor);

		void GenerateConstantBufferView(UINT size, DirectX12LoaderDescriptor descriptor);
		DirectX12VertexBufferView GenerateVertexBufferView(UINT stride, UINT size);
		DirectX12IndexBufferView GenerateIndexBufferView(UINT size);

		inline D3D12_RESOURCE_STATES GetState() const { return m_CurrentState; };
	private:
		ComPtr<ID3D12Resource> m_Resource;
		DirectX12BarrierTracker m_StateTracker;

		D3D12_RESOURCE_STATES m_CurrentState;
		D3D12_RESOURCE_STATES m_LastState;
	};
};
