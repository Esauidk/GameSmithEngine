#pragma once
#include "GameSmithEngine/Core/Core.h"
#include "GameSmithEngine/Rendering/RenderAgnostics/RenderComponents/Texture.h"
#include "GameSmithEngine/Rendering/DirectX12/Resources/DirectX12Resource.h"

namespace GameSmith {
	
	class DirectX12TextureBuffer {
	public:
		DirectX12TextureBuffer(BYTE* data, TextureMetadata metadata, TextureType type, TextureMisc extra = TextureMisc::Normal, std::string name = "");
		DirectX12TextureBuffer(TextureMetadata metadata, TextureType type, TextureMisc extra = TextureMisc::Normal, std::string name = "");
		void UpdateData(BYTE* data);

		void SetUploadGPUBlock();
		DirectX12BarrierTracker& GetStateTracker() { return m_GpuBuffer->GetResourceStateTracker(); }

		DirectX12Resource* GetGPUResource() { return m_GpuBuffer.get(); }
		DirectX12Resource* GetCPUResource() { return m_CpuBuffer.get(); }

		ID3D12Resource* GetResource() { return m_GpuBuffer->GetResource(); }
	private:
		void InitializeBuffers(TextureMetadata metadata, TextureType type, TextureMisc extra, std::string name);
	private:
		TextureMetadata m_Metadata;

		Ref<DirectX12Resource> m_GpuBuffer;
		Ref<DirectX12Resource> m_CpuBuffer;
		UINT m_BufferSize;
		UINT m_UploadSignal;
		bool m_Uploaded;
	};
};
