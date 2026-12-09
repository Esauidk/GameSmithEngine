#pragma once

#include <wrl.h>
#include <d3d12.h>

using Microsoft::WRL::ComPtr;

enum D3D12_RESOURCE_STATES;

namespace GameSmith{
	class DirectX12CommandContextBase;

	class DirectX12BarrierTracker {
	public:
		void Init(D3D12_RESOURCE_STATES initialState, ID3D12Resource* resource);
		void AssumeState(D3D12_RESOURCE_STATES newCurrentState) { m_LastState = m_CurrentState;  m_CurrentState = newCurrentState; }
		bool TransitionBarrier(D3D12_RESOURCE_STATES nextState, DirectX12CommandContextBase* context);
		void UndoTransition(DirectX12CommandContextBase* context);

		inline D3D12_RESOURCE_STATES GetState() const { return m_CurrentState; };
	private:
		ComPtr<ID3D12Resource> m_Resource;

		D3D12_RESOURCE_STATES m_CurrentState;
		D3D12_RESOURCE_STATES m_LastState;

		bool m_IsInit;
	};
};
