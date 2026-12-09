#pragma once
#include "GameSmithEngine/Rendering/DirectX12/Util/third-party/d3dx12.h"
#include "GameSmithEngine/Rendering/DirectX12/Resources/DirectX12Resource.h"

namespace GameSmith {
	class DirectX12BarrierWrapper {
	public:
		DirectX12BarrierWrapper(const CD3DX12_RESOURCE_BARRIER barrier, ComPtr<ID3D12Resource> resource) : m_LowLevelBarrier(barrier), m_Resource(resource) {}
		CD3DX12_RESOURCE_BARRIER& GetBarrier() { return m_LowLevelBarrier; }
		const ComPtr<ID3D12Resource> GetUniqueResourceReference() { return m_Resource; }
	private:
		CD3DX12_RESOURCE_BARRIER m_LowLevelBarrier;
		ComPtr<ID3D12Resource> m_Resource;
	};
};
