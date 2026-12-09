#include "gepch.h"
#include "DirectX12RendererAPI.h"
#include "GameSmithEngine/Rendering/DirectX12/Util/DirectX12Util.h"
#include "GameSmithEngine/Rendering/DirectX12/Util/DirectX12ShaderUtils.h"

#include "GameSmithEngine/Rendering/DirectX12/RenderComponents/DirectX12PipelineState.h"
#include "GameSmithEngine/Rendering/DirectX12/RenderComponents/DirectX12RootSignature.h"

#include "GameSmithEngine/Rendering/DirectX12/RenderComponents/DirectX12VertexBuffer.h"
#include "GameSmithEngine/Rendering/DirectX12/RenderComponents/DirectX12IndexBuffer.h"
#include "GameSmithEngine/Rendering/DirectX12/RenderComponents/ConstantBuffers/DirectX12VRAMConstantBuffer.h"
#include "GameSmithEngine/Rendering/DirectX12/RenderComponents/ConstantBuffers/DirectX12DirectConstantBuffer.h"

#include "GameSmithEngine/Rendering/DirectX12/RenderComponents/Texture/DirectX12Texture2D.h"
#include "GameSmithEngine/Rendering/DirectX12/RenderComponents/Texture/DirectX12RenderTexture.h"
#include "GameSmithEngine/Rendering/DirectX12/RenderComponents/DirectX12Sampler.h"

#include "GameSmithEngine/Rendering/DirectX12/RenderComponents/DirectX12InputLayout.h"


namespace GameSmith {
	DirectX12RendererAPI::DirectX12RendererAPI(): m_Core(DirectX12Core::CreateCore())
	{
	}

	DirectX12RendererAPI::~DirectX12RendererAPI()
	{
		m_Core.DestroyCore();
	}

	void DirectX12RendererAPI::DrawIndexed(UINT indecies, UINT instances)
	{
		
		auto& core = GameSmith::DirectX12Core::GetCore();
		auto context = core.GetDirectCommandContext();
		auto& list = context->GetCommandList();
		auto& state = context->GetStateManager();

		state.BindState();
		list->DrawIndexedInstanced(indecies, instances, 0, 0, 0);

		if (!m_CurrentVertexBuffer.alreadyCached)
		{
			m_CurrentVertexBuffer.alreadyCached = true;
			m_CurrentVertexBuffer.Resource->Use();
			m_CurrentFrameResources.push_back(m_CurrentVertexBuffer.Resource);
		}

		if (!m_CurrentIndexBuffer.alreadyCached)
		{
			m_CurrentIndexBuffer.alreadyCached = true;
			m_CurrentFrameResources.push_back(m_CurrentIndexBuffer.Resource);
		}
	}

	Ref<VertexBuffer> DirectX12RendererAPI::CreateVertexBuffer(BYTE* data, int vertexByteSize, int vertexCount)
	{
		return Ref<VertexBuffer>(new DirectX12VertexBuffer(data, vertexByteSize, vertexCount));
	}

	void DirectX12RendererAPI::SetVertexBuffer(Ref<VertexBuffer> vbuffer)
	{
		auto context = m_Core.GetDirectCommandContext();
		auto dx12Buf = CastPtr<DirectX12VertexBuffer>(vbuffer);
		D3D12_VERTEX_BUFFER_VIEW view = dx12Buf->GenerateView();
		context->GetStateManager().SetVBV(view);
		m_CurrentVertexBuffer = { vbuffer };
	}

	Ref<IndexBuffer> DirectX12RendererAPI::CreateIndexBuffer(unsigned int* data, unsigned int indexCount)
	{
		return Ref<IndexBuffer>(new DirectX12IndexBuffer(data, indexCount));
	}

	void DirectX12RendererAPI::SetIndexBuffer(Ref<IndexBuffer> ibuffer)
	{
		auto context = m_Core.GetDirectCommandContext();
		auto dx12Buf = CastPtr<DirectX12IndexBuffer>(ibuffer);
		D3D12_INDEX_BUFFER_VIEW view = dx12Buf->GenerateView();
		context->GetStateManager().SetIBV(view);
		m_CurrentIndexBuffer = { ibuffer };
	}

	Ref<Shader> DirectX12RendererAPI::LoadShader(std::string path)
	{
		return Ref<Shader>(new DirectX12Shader(path));
	}

	Ref<Shader> DirectX12RendererAPI::LoadShader(const char* byteCode, unsigned int length)
	{
		return Ref<Shader>(new DirectX12Shader(byteCode, length));
	}

	Ref<const char> DirectX12RendererAPI::CompileShader(const Stages stage, const char* rawCode, const unsigned int length, const char* entryPt, ShaderIncludeCache* includeCache, unsigned int* outSize)
	{
		const std::string model = TranslateStageToShaderModel(stage);
		Ref<const char> compiledShader = m_ShaderCompiler.CompileShader(rawCode, length, entryPt, model.c_str(), includeCache, outSize);
		if (compiledShader == nullptr) {
			GE_CORE_ERROR("Shader compilation failed for entry point {0} with model {1}", entryPt, model);
		}

		return compiledShader;
	}

	Ref<ConstantBuffer> DirectX12RendererAPI::CreateConstantBuffer(UINT size, std::string name, UpdateFrequency frequency)
	{
		switch (frequency)
		{
		case GameSmith::UpdateFrequency::Never:
			return Ref<ConstantBuffer>(new DirectX12VRAMConstantBuffer(size, name));
		case GameSmith::UpdateFrequency::OncePerFrame:
			return Ref<ConstantBuffer>(new DirectX12DirectConstantBuffer(m_UploadHeap, size));
		case GameSmith::UpdateFrequency::OncePerDrawCall:
			return Ref<ConstantBuffer>(new DirectX12DirectConstantBuffer(m_UploadHeap, size));
		default:
			GE_CORE_ASSERT(false, "Unhandled update frequency");
			return nullptr;
		}
	}

	Ref<ConstantBuffer> DirectX12RendererAPI::CreateConstantBuffer(UINT size, UpdateFrequency frequency)
	{
		switch (frequency)
		{
		case GameSmith::UpdateFrequency::Never:
			return Ref<ConstantBuffer>(new DirectX12VRAMConstantBuffer(size));
		case GameSmith::UpdateFrequency::OncePerFrame:
			return Ref<ConstantBuffer>(new DirectX12DirectConstantBuffer(m_UploadHeap, size));
		case GameSmith::UpdateFrequency::OncePerDrawCall:
			return Ref<ConstantBuffer>(new DirectX12DirectConstantBuffer(m_UploadHeap, size));
		default:
			GE_CORE_ASSERT(false, "Unhandled update frequency");
			return nullptr;
		}
	}

	void DirectX12RendererAPI::SetConstantBuffer(Ref<ConstantBuffer> cbuffer, Stages stage, ShaderConstantType constantType)
	{
		auto context = m_Core.GetDirectCommandContext();
		auto dx12Buf = CastPtr<DirectX12ConstantBuffer>(cbuffer);
		D3D12_GPU_VIRTUAL_ADDRESS add = dx12Buf->GetGPUReference();
		D3D12_CPU_DESCRIPTOR_HANDLE descriptor = dx12Buf->GetDescriptor();

		DirectX12ConstantBufferView view;
		view.m_View = descriptor;
		view.m_GPUAdd = add;

		UINT index = (UINT)constantType;

		context->GetStateManager().SetCBV(stage, view, index);
	}

	Ref<Texture2D> DirectX12RendererAPI::CreateTexture2D(char* data, UINT size)
	{
		return Ref<Texture2D>(new DirectX12Texture2D(data, size));
	}

	Ref<RenderTexture> DirectX12RendererAPI::CreateRenderTexture(unsigned int width, unsigned int height, std::string name)
	{
		return Ref<RenderTexture>(new DirectX12RenderTexture(width, height, name));
	}

	Ref<RenderTexture> DirectX12RendererAPI::CreateRenderTexture(unsigned int width, unsigned int height, float* clearColor, std::string name)
	{
		return Ref<RenderTexture>(new DirectX12RenderTexture(width, height, clearColor, name));
	}

	void DirectX12RendererAPI::ResizeRenderTexture(Ref<RenderTexture> rt, unsigned int width, unsigned int height) {
		rt->UpdateSize(width, height);

		if (m_CurrentRenderTextures[0].Resource == rt) {
			SetViewportAndRect(0, 0, (float)width, (float)height);
		}
	}

	void DirectX12RendererAPI::SetViewportAndRect(float posX, float posY, float width, float height)
	{
		auto rect = CD3DX12_RECT(posX, posY, width, height);
		auto viewport = CD3DX12_VIEWPORT((FLOAT)posX, (FLOAT)posY, (FLOAT)width, (FLOAT)height);

		auto& stateManager = m_Core.GetDirectCommandContext()->GetStateManager();
		stateManager.SetRects(&rect, 1);
		stateManager.SetViewports(&viewport, 1);
	}

	void DirectX12RendererAPI::SetRenderTexture(Ref<RenderTexture> rt, UINT index)
	{
		auto context = m_Core.GetDirectCommandContext();
		auto castRT = CastPtr<DirectX12RenderTexture>(rt);

		castRT->ChangeState(RTState::WRITE);
		auto descriptor = castRT->GetRenderTargetHandle();

		DirectX12RenderTargetView view;
		view.m_View = descriptor;
		view.m_Format = DXGI_FORMAT_R8G8B8A8_UNORM;

		context->GetStateManager().SetRenderTargets(view, index);
		m_CurrentRenderTextures[index] = { rt };

		SetViewportAndRect(0, 0, (float)rt->GetWidth(), (float)rt->GetHeight());
	}

	void DirectX12RendererAPI::SetTexture2D(Ref<Texture2D> tex, UINT slot, Stages stage)
	{
		auto context = m_Core.GetDirectCommandContext();
		auto castTex2d = CastPtr<DirectX12Texture2D>(tex);
		D3D12_CPU_DESCRIPTOR_HANDLE descriptor = castTex2d->GetSRVHandle();

		DirectX12ShaderResourceView view;
		view.m_View = descriptor;

		context->GetStateManager().SetSRV(stage, view, slot);
	}

	Ref<Sampler> DirectX12RendererAPI::CreateSampler(FilterType img, PaddingMethod padMode)
	{
		return Ref<Sampler>(new DirectX12Sampler(img, padMode));
	}

	void DirectX12RendererAPI::SetSampler(Ref<Sampler> sampler, Stages stage)
	{
		auto context = m_Core.GetDirectCommandContext();
		auto castSampler = CastPtr<DirectX12Sampler>(sampler);
		D3D12_CPU_DESCRIPTOR_HANDLE descriptor = castSampler->GetDescriptor();

		DirectX12SamplerView view;
		view.m_View = descriptor;

		// TODO: Define way to set the index
		context->GetStateManager().SetSampler(stage, view, 0);
	}

	void DirectX12RendererAPI::SetTopology(TopologyType& type, bool tesselation)
	{
		auto context = m_Core.GetDirectCommandContext();
		D3D12_PRIMITIVE_TOPOLOGY d3Type = TranslateTopListType(type, tesselation);
		context->GetStateManager().SetTop(d3Type);
	}

	Ref<GraphicsPipelineStateObject> DirectX12RendererAPI::CreateGraphicsPipelineState(PipelineStateInitializer& init)
	{
		// TODO: Grab current reference to root signature instead of recreating instance
		auto root = Ref<DirectX12RootSignature>(new DirectX12RootSignature());
		root->InitGenericRootSignature(D3D12_ROOT_SIGNATURE_FLAG_NONE, false, init.tesselation);
		

		// TODO: Make rtv and depth format configurable
		D3D12_RT_FORMAT_ARRAY rtvFormats = {};
		rtvFormats.NumRenderTargets = init.numRT;
		for (unsigned int i = 0; i < init.numRT; i++) {
			rtvFormats.RTFormats[i] = DXGI_FORMAT_R8G8B8A8_UNORM;
		}
		
		CD3DX12_RASTERIZER_DESC rastDsc(
			D3D12_FILL_MODE_SOLID,
			D3D12_CULL_MODE_BACK,
			FALSE, D3D12_DEFAULT_DEPTH_BIAS,
			D3D12_DEFAULT_DEPTH_BIAS_CLAMP,
			D3D12_DEFAULT_SLOPE_SCALED_DEPTH_BIAS,
			TRUE, FALSE, FALSE,
			0,
			D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF
		);

		BufferLayoutBuilder layout = { 
			{"POSITION", ContainerDataType::Float3}, 
			{"UV_TEXCOORD", ContainerDataType::Float2}, 
			{"NORMAL", ContainerDataType::Float3} 
		};
		DirectX12InputLayout dxLayout(layout);
		DirectX12PipelineArgs args = {
			{root->GetInternalRootSignature(),
			dxLayout.GetInternalLayout(),
			TranslateTopType(init.toplopgyType, init.tesselation),
			rastDsc,
			SHADER_STATE_STREAM_NULL_SAFE(init.shaderSet.shaders[STAGE_HULL], CD3DX12_PIPELINE_STATE_STREAM_HS),
			SHADER_STATE_STREAM_NULL_SAFE(init.shaderSet.shaders[STAGE_DOMAIN], CD3DX12_PIPELINE_STATE_STREAM_DS),
			SHADER_STATE_STREAM_NULL_SAFE(init.shaderSet.shaders[STAGE_VERTEX],  CD3DX12_PIPELINE_STATE_STREAM_VS),
			SHADER_STATE_STREAM_NULL_SAFE(init.shaderSet.shaders[STAGE_PIXEL],  CD3DX12_PIPELINE_STATE_STREAM_PS),
			DXGI_FORMAT_D32_FLOAT,
			rtvFormats
			} 
		};

		auto stateRef = Ref<DirectX12PipelineState>(new DirectX12PipelineState());
		stateRef->Create(args);

		auto refData = Ref<DirectX12GraphicsPipelineState>(new DirectX12GraphicsPipelineState(stateRef, root));

		return refData;
	}

	void DirectX12RendererAPI::SetGraphicsPipelineState(Ref<GraphicsPipelineStateObject> pso)
	{
		m_Core.GetDirectCommandContext()->GetStateManager().SetGraphicsPipelineState(CastPtr<DirectX12GraphicsPipelineState>(pso));
	}

	void DirectX12RendererAPI::SubmitRecording()
	{
		for (auto& rt : m_CurrentRenderTextures) {
			if (rt.Resource != nullptr && !rt.alreadyCached) {
				rt.alreadyCached = true;
				rt.Resource->Use();
				m_CurrentFrameResources.push_back(rt.Resource);
			}
		}

		auto copyContext = m_Core.GetCopyCommandContext();
		auto directContext = m_Core.GetDirectCommandContext();

		copyContext->FinalizeCommandList();
		copyContext->SubmitCommandLists();

		directContext->FinalizeCommandList();
		directContext->SubmitCommandLists();
	}

	void DirectX12RendererAPI::FlushDataTransfer()
	{
		auto copyContext = m_Core.GetCopyCommandContext();
		copyContext->FinalizeCommandList();
		copyContext->SubmitCommandLists();
	}

	void DirectX12RendererAPI::CompleteFrameSubmissions()
	{
		unsigned int frameId = m_Core.FrameCompletedRecording();
		m_FrameIdToLifeIndex[frameId] = m_UploadHeap.IncrementLifeIndex();
		m_ResourceLifetimes[frameId] = std::move(m_CurrentFrameResources);
		m_CurrentFrameResources.clear();

		m_CurrentIndexBuffer.alreadyCached = false;
		m_CurrentVertexBuffer.alreadyCached = false;
		for (auto& rt : m_CurrentRenderTextures) {
			rt.alreadyCached = false;
		}


		// Go through our life groups and clean up groups that have completed frames
		for (auto it = m_FrameIdToLifeIndex.begin(); it != m_FrameIdToLifeIndex.end(); ) {
			if (it->first < frameId && m_Core.GetNextFrameID() > it->first) {
				m_UploadHeap.Flush(it->second);
				it = m_FrameIdToLifeIndex.erase(it);
			}
			else {
				++it;
			}
		}

		for (auto it = m_ResourceLifetimes.begin(); it != m_ResourceLifetimes.end(); ) {
			if (it->first < frameId && m_Core.GetNextFrameID() > it->first) {
				for (auto& resource : it->second) {
					resource->Release();
				}
				it = m_ResourceLifetimes.erase(it);
			}
			else {
				++it;
			}
		}
	}
};
