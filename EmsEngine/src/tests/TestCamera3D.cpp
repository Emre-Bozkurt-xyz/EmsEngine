#include "TestCamera3D.h"

#include "Renderer.h"
#include "imgui/imgui.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include <iostream>

namespace test {

	TestCamera3D::TestCamera3D()
		: m_Proj(glm::perspective(glm::radians(85.0f), 960.0f / 540.0f, 0.1f, 100.0f)),
		m_View(glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, -3))),
		m_TranslationA(-1.0f, 0.0f, 0.0f), m_TranslationB(1.0f, 0.0f, 0.0f)
	{
		glViewport(0, 0, 960, 540);
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);

		glDisable(GL_CULL_FACE);

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		// Set up cube
		float vertices[] = {
			// front
			-0.5f, -0.5f,  0.5f,
			 0.5f, -0.5f,  0.5f,
			 0.5f,  0.5f,  0.5f, 
			-0.5f,  0.5f,  0.5f, 
			// back
			-0.5f, -0.5f, -0.5f, 
			 0.5f, -0.5f, -0.5f, 
			 0.5f,  0.5f, -0.5f,
			-0.5f,  0.5f, -0.5f,
		};

		unsigned int indices[] = {
			//front
			0, 1, 2,
			2, 3, 0,
			//right
			1, 5, 6,
			6, 2, 1,
			//back
			7, 6, 5,
			5, 4, 7,
			//left
			4, 0, 3,
			3, 7, 4,
			//bottom
			4, 5, 1,
			1, 0, 4,
			//top
			3, 2, 6,
			6, 7, 3
		};

		m_VAO = std::make_unique<VertexArray>();
		m_VBO = std::make_unique<VertexBuffer>(vertices, (unsigned int)sizeof(vertices));
		VertexBufferLayout layout;
		layout.Push<float>(3);
		m_VAO->AddBuffer(*m_VBO, layout);
		m_IBO = std::make_unique<IndexBuffer>(indices, 36);

		m_Shader = std::make_unique<Shader>("res/shaders/Basic.shader");
		m_Shader->Bind();
		/*m_Texture = std::make_unique<Texture>("res/textures/image.png");
		m_Shader->SetUniform1i("u_Texture", 0);*/

		m_Shader->Unbind();
		m_VAO->Unbind();
		m_VBO->Unbind();
		m_IBO->Unbind();
	}

	TestCamera3D::~TestCamera3D()
	{
	}

	void TestCamera3D::OnUpdate(float deltaTime)
	{
	}

	void TestCamera3D::OnRender()
	{
		GLCall(glClearColor(0.0f, 0.0f, 0.0f, 1.0f));
		GLCall(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

		Renderer renderer;

		//m_Texture->Bind();
		{
			m_Model = glm::translate(glm::mat4(1.0f), m_TranslationA);
			glm::mat4 mvp = m_Proj * m_View * m_Model;
			m_Shader->Bind();
			m_Shader->SetUniformMat4f("u_MVP", mvp);
			m_Shader->SetUniform4f("u_Color", r1, 0.3f, 0.8f, 1.0f);
			renderer.Draw(*m_VAO, *m_IBO, *m_Shader);

			if (r1 > 1.0f)
				step1 = -0.05f;
			else if (r1 < 0.0f)
				step1 = 0.05f;
			r1 += step1;
		}
		{
			m_Model = glm::translate(glm::mat4(1.0f), m_TranslationB);
			glm::mat4 mvp = m_Proj * m_View * m_Model;
			m_Shader->Bind();
			m_Shader->SetUniformMat4f("u_MVP", mvp);
			m_Shader->SetUniform4f("u_Color", r2, 0.3f, 0.8f, 1.0f);
			renderer.Draw(*m_VAO, *m_IBO, *m_Shader);

			if (r2 > 1.0f)
				step2 = -0.05f;
			else if (r2 < 0.0f)
				step2 = 0.05f;
			r2 += step2;
		}
		//m_Texture->Unbind();
		GLenum error;
		while ((error = glGetError()) != GL_NO_ERROR) {
			std::cout << "OpenGL Error: " << error << std::endl;
		}

	}

	void TestCamera3D::OnImGuiRender()
	{
		ImGui::SliderFloat3("TranslationA", &m_TranslationA.x, -3.0f, 3.0f);
		ImGui::SliderFloat3("TranslationB", &m_TranslationB.x, -3.0f, 3.0f);

		ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
	}

}
