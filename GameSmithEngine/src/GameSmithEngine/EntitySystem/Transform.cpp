#include "gepch.h"
#include "Transform.h"

#include "GameSmithEngine/Core/Log.h"
#include "GameSmithEngine/ResourceManagement/ResourceAssetHelper.h"

namespace GameSmith {

	Transform::Transform() : 
		m_GlobalPosition(0, 0, 0),
		m_LocalPosition(0, 0, 0),
		m_GlobalRotation(0, 0, 0),
		m_LocalRotation(0, 0, 0),
		m_GlobalScale(1, 1, 1),
		m_LocalScale(1, 1, 1),
		m_CoordinateFrame(nullptr)
	{
		UpdateGlobalPosition();
		UpdateGlobalRotation();
		UpdateGlobalScale();
	}

	void Transform::SetPosition(glm::vec3 newPos)
	{
		m_LocalPosition = newPos;
		UpdateGlobalPosition();

		for (auto children : m_ChildrenFrames) {
			children->UpdateGlobalPosition();
		}
	}

	void Transform::SetRotation(glm::vec3 newRotation)
	{
		m_LocalRotation = newRotation;
		UpdateGlobalRotation();

		for (auto children : m_ChildrenFrames) {
			children->UpdateGlobalRotation();
		}
	}

	void Transform::SetScale(glm::vec3 newScale)
	{
		m_LocalScale = newScale;
		UpdateGlobalScale();

		for (auto children : m_ChildrenFrames) {
			children->UpdateGlobalScale();
		}
	}

	void Transform::SetCoordinateFrame(Transform* newFrame)
	{
		m_CoordinateFrame = newFrame;
		newFrame->AddChildrenCoordinateFrame(this);
		UpdateMatrix();
	}

	void Transform::RemoveChildCoordinateFrame(Transform* oldFrame)
	{
		for (auto it = m_ChildrenFrames.begin(); it != m_ChildrenFrames.end(); it++) {
			if (*it == oldFrame) {
				m_ChildrenFrames.erase(it);
				break;
			}
		}
	}

	Ref<char> Transform::Serialize()
	{
		BinaryStreamWriter writer(RequiredSpace());

		TransformSerializeData data;
		data.Position = m_GlobalPosition;
		data.Rotation = m_GlobalRotation;
		data.Scale = m_GlobalScale;

		writer.WriteClass<TransformSerializeData>(&data);

		return writer.GetBuffer();
	}

	void Transform::Serialize(char* byteStream, unsigned int availableBytes)
	{
		unsigned int reqSize = RequiredSpace();
		GE_CORE_ASSERT(availableBytes >= reqSize, "Unable to serialize transform, not enough space");

		BinaryStreamWriter writer(byteStream, reqSize);
		TransformSerializeData data;
		data.Position = m_GlobalPosition;
		data.Rotation = m_GlobalRotation;
		data.Scale = m_GlobalScale;

		writer.WriteClass<TransformSerializeData>(&data);
	}

	unsigned int Transform::RequiredSpace() const
	{
		return sizeof(TransformSerializeData);
	}

	void Transform::Deserialize(char* inData, unsigned int size)
	{
		BinaryStreamReader reader(inData, size);
		auto data = reader.ReadClass<TransformSerializeData>();
		SetPosition(data->Position);
		SetRotation(data->Rotation);
		SetScale(data->Scale);
	}

	void Transform::UpdateMatrix()
	{
		m_ModelMatrix = glm::translate(glm::mat4(1.0f), m_GlobalPosition) *
			glm::rotate(glm::mat4(1.0f), m_GlobalRotation.z, glm::vec3(0, 0, 1)) *
			glm::rotate(glm::mat4(1.0f), m_GlobalRotation.x, glm::vec3(1, 0, 0)) *
			glm::rotate(glm::mat4(1.0f), m_GlobalRotation.y, glm::vec3(0, 1, 0)) * 
			glm::scale(glm::mat4(1.0f), m_GlobalScale);

		for (auto children : m_ChildrenFrames) {
			children->UpdateMatrix();
		}

	}

	void Transform::UpdateGlobalPosition()
	{
		if (m_CoordinateFrame != nullptr) {
			m_GlobalPosition = m_CoordinateFrame->m_GlobalPosition + m_LocalPosition;
		}
		else {
			m_GlobalPosition = m_LocalPosition;
		}

		UpdateMatrix();
	}

	void Transform::UpdateGlobalRotation()
	{
		if (m_CoordinateFrame != nullptr) {
			m_GlobalRotation = m_CoordinateFrame->m_GlobalRotation + m_LocalRotation;
		}
		else {
			m_GlobalRotation = m_LocalRotation;
		}

		UpdateMatrix();
	}

	void Transform::UpdateGlobalScale()
	{
		if (m_CoordinateFrame != nullptr) {
			m_GlobalScale = m_CoordinateFrame->m_GlobalScale * m_LocalScale;
		}
		else {
			m_GlobalScale = m_LocalScale;
		}

		UpdateMatrix();
	}
};

