#include "TestingLayer.h"
#include "GameSmithEngine/ResourceManagement/ResourceLoaders/HeapResourceLoader.h"
#include "GameSmithEngine/Rendering/DirectX12/DirectX12ShaderCompiler.h"
#include "GameSmithEngine/Rendering/RenderAgnostics/Shaders/ShaderIncludeCache.h"

GE_REGISTERCOMPONENT(TestLayerComponent)

struct TestStruct {
	int val;
};

struct TestStruct2 {
	GameSmith::Ref<GameSmith::JobBatchCounter> waitMarker;
	int val;
};

void Test(GameSmith::JobStandardParamters jobParams, void* ptr) {
	TestStruct* t = static_cast<TestStruct*>(ptr);

	GE_APP_INFO("{0}, {1}", jobParams.batchIndex, t->val);
	GameSmith::WorkerCompleteCurrentJob();
}

void Test2(GameSmith::JobStandardParamters jobParams, void* ptr) {
	TestStruct2* t = static_cast<TestStruct2*>(ptr);

	GameSmith::WorkerPauseCurrentJob(t->waitMarker);
	GE_APP_INFO("{0}, {1}", jobParams.batchIndex ,t->val);
}

TestingLayer::TestingLayer() : GameSmith::Layer("Testing Layer")
{
	GameSmith::PerspectiveCamera camera;

	glm::vec3 testPos(1.1f, 2.2f, 3.3f);
	auto camPos = camera.WorldToScreen(testPos);
	auto worldPos = camera.ScreenToWorld(glm::vec3(camPos.x, camPos.y, 1.0f));

	auto renderManager = GameSmith::RenderingManager::GetInstance();
	
	float color[4] = { 0.07f, 0.0f, 0.12f, 1.0f };
	m_RenderTex = renderManager->GetRenderAPI()->CreateRenderTexture(GameSmith::Application::Get().GetWindow()->GetWidth(), GameSmith::Application::Get().GetWindow()->GetHeight(), color);
	GameSmith::RegisterEvent<GameSmith::WindowResizeEvent>(&GameSmith::Window::s_Resized, GE_BIND_EVENT_FN(GameSmith::RenderTexture::WindowResized, m_RenderTex.get()), false);
	renderManager->GetRenderAPI()->SetRenderTexture(m_RenderTex, 0);
	renderManager->SetFrameTexture(m_RenderTex);
}

void TestingLayer::OnImGuiRender()
{
}

void TestingLayer::OnUpdate(float dt) 
{
	auto renderManager = GameSmith::RenderingManager::GetInstance();
	renderManager->SetForClear(m_RenderTex);
}
