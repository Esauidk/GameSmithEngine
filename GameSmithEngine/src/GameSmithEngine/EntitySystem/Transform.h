#pragma once
#include "GameSmithEngine/ThirdPartySetups/GLM/GLMDefines.h"
#include <glm/gtc/matrix_transform.hpp>
#include "GameSmithEngine/Core/Core.h"
#include "GameSmithEngine/SerializeableFiles/Serializable.h"

namespace GameSmith {
	class GE_API Transform : public AbstractBaseSerializeable
	{
	public:
		Transform();
		inline bool HasChanged() { return m_ModelMatrix != m_LastMatrix; }

		void SetPosition(glm::vec3 newPos);
		inline glm::vec3 GetPosition() const { return m_GlobalPosition; }
		inline glm::vec3 GetLocalPosition() const { return m_LocalPosition; }

		void SetRotation(glm::vec3 newRotation);
		inline glm::vec3 GetRotation() const { return m_GlobalRotation; }
		inline glm::vec3 GetLocalRotation() const { return m_LocalRotation; }

		void SetScale(glm::vec3 newScale);
		inline glm::vec3 GetScale() const { return m_GlobalScale; }
		inline glm::vec3 GetLocalScale() const { return m_LocalScale; }

		void SetCoordinateFrame(Transform* newFrame);
		inline void AddChildrenCoordinateFrame(Transform* newFrame) { m_ChildrenFrames.push_back(newFrame); }
		void RemoveChildCoordinateFrame(Transform* oldFrame);

		inline glm::mat4 GetModelMatrix() const { return m_ModelMatrix; }

		virtual Ref<char> Serialize() override;
		virtual void Serialize(char* byteStream, unsigned int availableBytes) override;
		virtual unsigned int RequiredSpace() const override;
		virtual void Deserialize(char* inData, unsigned int size) override;
	private:
		void UpdateMatrix();
		void UpdateGlobalPosition();
		void UpdateGlobalRotation();
		void UpdateGlobalScale();
	private:
		std::vector<Transform*> m_ChildrenFrames;
		bool m_Changed;

		glm::vec3 m_GlobalPosition;
		glm::vec3 m_GlobalRotation;
		glm::vec3 m_GlobalScale;
		glm::vec3 m_LocalPosition;
		glm::vec3 m_LocalRotation;
		glm::vec3 m_LocalScale;

		glm::mat4 m_ModelMatrix;
		glm::mat4 m_Frame;

		struct TransformSerializeData {
			glm::vec3 Position;
			glm::vec3 Rotation;
			glm::vec3 Scale;
		};

		// Has no ownership of this frame
		Transform* m_CoordinateFrame;

		glm::mat4 m_LastMatrix;
	};
};


