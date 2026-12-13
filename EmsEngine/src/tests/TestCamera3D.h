#pragma once

#include "Test.h"

#include "VertexBuffer.h"
#include "VertexBufferLayout.h"
#include "IndexBuffer.h" 
#include "VertexArray.h"
#include "Shader.h"
#include "Texture.h"

#include <memory>

namespace test {
	class TestCamera3D : public Test
	{
	public:
		TestCamera3D();
		~TestCamera3D();

		void OnUpdate(float deltaTime) override;
		void OnRender() override;
		void OnImGuiRender() override;
	private:
		std::unique_ptr <Shader> m_Shader;
		std::unique_ptr<VertexArray> m_VAO;
		std::unique_ptr <VertexBuffer> m_VBO;
		std::unique_ptr <IndexBuffer> m_IBO;
		std::unique_ptr <Texture> m_Texture;

		glm::vec3 m_TranslationA, m_TranslationB;
		glm::mat4 m_Proj, m_View, m_Model;
		float r1 = 0.0f, r2 = 0.5f;
		float step1 = 0.05f, step2 = 0.05f;
	};
}