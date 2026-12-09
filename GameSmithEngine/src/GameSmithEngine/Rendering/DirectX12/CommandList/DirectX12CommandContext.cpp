#include "gepch.h"
#include "DirectX12CommandContext.h"

#include "GameSmithEngine/Core/Log.h"

#include "GameSmithEngine/Rendering/DirectX12/DirectX12Core.h"

namespace GameSmith {

	void DirectX12CommandContextBase::StartCommandList()
	{
		if (m_CurrentList.isOpen()) {
			GE_CORE_ASSERT(false, "Command List is already open! Close this list if it is meant to be finished");
		}

		m_CurrentList = m_Queue.GetCommandList();
		if (m_QueueType == DirectX12QueueType::Direct) {
			m_StateManager.NewCommandList();
		}
		
		int latestCompletedSignal = -1;
		for (auto it = m_ResourceDeps.begin(); it != m_ResourceDeps.end();) {
			if (it->first < latestCompletedSignal || latestCompletedSignal == -1) {
				if (m_Queue.IsFenceComplete(it->first)) {
					latestCompletedSignal = it->first;
					it = m_ResourceDeps.erase(it);
				}
				else {
					++it;
				}
			}
			else {
				it = m_ResourceDeps.erase(it);
			}
		}
	}

	void DirectX12CommandContextBase::SubmitCommandLists()
	{
		m_LastSignal = m_Queue.ExecuteCommandLists(m_CompletedLists);

		auto& core = DirectX12Core::GetCore();
		for (unsigned int type = 0; type < DirectX12QueueType::NUM_QUEUES; type++) {
			if (m_WaitRequests[type]) {
				core.InitializeQueueWait(m_QueueType, (DirectX12QueueType)type,  m_LastSignal);
				m_WaitRequests[type] = false;
			}
		}

		for (auto& barrier : m_CompletedBarriers) {
			m_ResourceDeps[m_LastSignal].push_back(barrier.GetUniqueResourceReference());
		}

		m_CompletedBarriers.clear();
		m_CompletedLists.clear();
	}

	void DirectX12CommandContextBase::FinalizeCommandList()
	{

		if (!m_CurrentList.isOpen()) {
			GE_CORE_ASSERT(false, "Command List is already closed! Open a new list");
		}
		
		FinalizeResourceBarriers();

		m_CurrentList.CloseList();
		m_CompletedLists.push_back(m_CurrentList);
		
		StartCommandList();
	}

	void DirectX12CommandContextBase::FinalizeResourceBarriers()
	{
		if (!m_Barriers.empty()) {
			std::vector<CD3DX12_RESOURCE_BARRIER> barriers;
			for (auto wrapper : m_Barriers) {
				barriers.push_back(wrapper.GetBarrier());
			}

			m_CurrentList->ResourceBarrier((UINT)barriers.size(), barriers.data());
		}

		m_CompletedBarriers.reserve(m_CompletedBarriers.size() + m_Barriers.size());
		m_CompletedBarriers.insert(
			m_CompletedBarriers.end(),
			std::make_move_iterator(m_Barriers.begin()),
			std::make_move_iterator(m_Barriers.end())
		);

		m_Barriers.clear();
	}

	DirectX12CommandContextBase::DirectX12CommandContextBase(DirectX12QueueType type) : m_QueueType(type), m_Queue(type), m_CurrentList(m_Queue.GetCommandList()), m_StateManager(DirectX12QueueType::Direct)
	{
	}
};

