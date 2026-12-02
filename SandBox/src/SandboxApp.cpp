#include <Hazel.h>

#include <imgui/imgui.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class ExampleLayer : public Hazel::Layer
{
public:
	ExampleLayer()
		: Layer("Example")
	{
		Hazel::Renderer::SetAPI(Hazel::API::OpenGL);

		//////////////////////////
		// TRIANGLE CREATION /////
		//////////////////////////

		// Create Triangle VertexArray
		m_TriangleVertexArray.reset(Hazel::Renderer::CreateVertexArray());

		{
			// Create Triangle VertexBuffer + BufferLayout
			auto vertices = std::to_array<float>({
				-0.5f, -0.5f, 0.0f, 0.8f, 0.2f, 0.8f, 1.0f,
				 0.5f, -0.5f, 0.0f, 0.2f, 0.3f, 0.8f, 1.0f,
				 0.0f,  0.5f, 0.0f, 0.8f, 0.8f, 0.2f, 1.0f
				});
			Hazel::Ref<Hazel::VertexBuffer> TriangleVertexBuffer(Hazel::Renderer::CreateVertexBuffer(
				vertices.data(),
				static_cast<int32_t>(sizeof(vertices))
			));
			Hazel::BufferLayout layout = {
				{ Hazel::ShaderDataType::Float3, "a_Position" },
				{ Hazel::ShaderDataType::Float4, "a_Color" }
			};
			TriangleVertexBuffer->SetLayout(layout);

			// Link Triangle VertexBuffer to the VertexArray
			m_TriangleVertexArray->AddVertexBuffer(TriangleVertexBuffer);
		}

		{
			// Create Triangle IndexBuffer
			auto indices = std::to_array<int32_t>({ 0, 1, 2 });
			Hazel::Ref<Hazel::IndexBuffer> TriangleIndexBuffer(Hazel::Renderer::CreateIndexBuffer(
				indices.data(),
				static_cast<int32_t>(indices.size())
			));

			// Link Triangle IndexBuffer to the VertexArray
			m_TriangleVertexArray->SetIndexBuffer(TriangleIndexBuffer);
		}

		{
			std::string TriangleVertexSrc = R"(
				#version 330 core

				layout(location = 0) in vec3 a_Position;
				layout(location = 1) in vec4 a_Color;

				uniform mat4 u_ViewProjection;
				uniform mat4 u_Transform;

				out vec3 v_Position;
				out vec4 v_Color;

				void main()
				{
					v_Position = a_Position;
					v_Color = a_Color;
					gl_Position = u_ViewProjection * u_Transform * vec4(a_Position, 1.0);
				}
			)";

			std::string TriangleFragmentSrc = R"(
				#version 330 core

				layout(location = 0) out vec4 color;

				in vec3 v_Position;
				in vec4 v_Color;

				void main()
				{
					color = vec4(v_Position * 0.5 + 0.5, 1.0);
					color = v_Color;
				}
			)";

			m_TriangleShader.reset(Hazel::Renderer::CreateShader(
				TriangleVertexSrc,
				TriangleFragmentSrc
			));
		}

		//////////////////////////
		// SQUARE CREATION ///////
		//////////////////////////

		// Create Square VertexArray
		m_SquareVertexArray.reset(Hazel::Renderer::CreateVertexArray());

		{
			// Create Square VertexBuffer + BufferLayout
			auto vertices = std::to_array<float>({
				-0.5f, -0.5f, 0.0f,
				 0.5f, -0.5f, 0.0f,
				 0.5f,  0.5f, 0.0f,
				-0.5f,  0.5f, 0.0f
				});
			Hazel::Ref<Hazel::VertexBuffer> SquareVertexBuffer(Hazel::Renderer::CreateVertexBuffer(
				vertices.data(),
				static_cast<int32_t>(sizeof(vertices))
			));
			Hazel::BufferLayout layout = {
				{ Hazel::ShaderDataType::Float3, "a_Position" }
			};
			SquareVertexBuffer->SetLayout(layout);

			// Link Square VertexBuffer to the VertexArray
			m_SquareVertexArray->AddVertexBuffer(SquareVertexBuffer);
		}

		{
			// Create Square IndexBuffer
			auto indices = std::to_array<int32_t>({
				0, 1, 2,
				2, 3, 0
				});
			Hazel::Ref<Hazel::IndexBuffer> SquareIndexBuffer(Hazel::Renderer::CreateIndexBuffer(
				indices.data(),
				static_cast<int32_t>(indices.size())
			));

			// Link Square IndexBuffer to the VertexArray
			m_SquareVertexArray->SetIndexBuffer(SquareIndexBuffer);
		}

		{
			std::string SquareVertexSrc = R"(
				#version 330 core

				layout(location = 0) in vec3 a_Position;

				uniform mat4 u_ViewProjection;
				uniform mat4 u_Transform;

				void main()
				{
					gl_Position = u_ViewProjection * u_Transform * vec4(a_Position, 1.0);
				}
			)";

			std::string SquareFragmentSrc = R"(
				#version 330 core

				layout(location = 0) out vec4 color;

				uniform vec3 u_Color;

				void main()
				{
					color = vec4(u_Color, 1.0);
				}
			)";

			m_SquareShader.reset(Hazel::Renderer::CreateShader(
				SquareVertexSrc,
				SquareFragmentSrc
			));
		}
	}

	void OnUpdate(Hazel::Timestep timestep) override
	{
		//////////////////////////
		// INPUT CHECK TIME //////
		//////////////////////////

		// Camera Position
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_A))
			m_CameraPosition.x -= m_CameraMoveSpeed * timestep;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_D))
			m_CameraPosition.x += m_CameraMoveSpeed * timestep;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_S))
			m_CameraPosition.y -= m_CameraMoveSpeed * timestep;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_W))
			m_CameraPosition.y += m_CameraMoveSpeed * timestep;
		// Camera Rotation
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_Q))
			m_CameraRotation += m_CameraRotationSpeed * timestep;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_E))
			m_CameraRotation -= m_CameraRotationSpeed * timestep;
		// Square Position
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_LEFT))
			m_SquarePosition.x -= m_SquareMovementSpeed* timestep;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_RIGHT))
			m_SquarePosition.x += m_SquareMovementSpeed* timestep;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_DOWN))
			m_SquarePosition.y -= m_SquareMovementSpeed* timestep;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_UP))
			m_SquarePosition.y += m_SquareMovementSpeed* timestep;

		//////////////////////////
		// RENDERER TIME /////////
		//////////////////////////

		Hazel::Renderer::SetClearColor({ 0.1f, 0.1f, 0.1f, 1 });
		Hazel::Renderer::Clear();

		m_Camera.SetPosition(m_CameraPosition);
		m_Camera.SetRotation(m_CameraRotation);

		Hazel::Renderer::BeginScene(m_Camera);

		// Draw Square
		m_SquareShader->Bind();
		m_SquareShader->UploadUniform<Hazel::ShaderDataType::Float3>("u_Color", m_SquareColor);
		glm::mat4 scale = glm::scale(glm::mat4(1.0f), glm::vec3(0.1f));
		for (int x = 0; x < 20; ++x)
		{
			for (int y = 0; y < 20; ++y)
			{
				glm::vec3 position(0.11f * x, 0.11f * y, 0.0f);
				glm::mat4 transform = glm::translate(glm::mat4(1.0f), position + m_SquarePosition) * scale;
				Hazel::Renderer::Submit(m_SquareShader, m_SquareVertexArray, transform);
			}
		}		
		//Draw Triangle
		Hazel::Renderer::Submit(m_TriangleShader, m_TriangleVertexArray);

		Hazel::Renderer::EndScene();
	}

	void OnImGuiRender() override
	{
		ImGui::Begin("Settings");
		ImGui::ColorEdit3("Square Color", glm::value_ptr(m_SquareColor));
		ImGui::End();
	}

	void OnEvent(Hazel::Event& event) override
	{

	}

private:
	Hazel::Ref<Hazel::VertexArray> m_TriangleVertexArray = nullptr;
	Hazel::Ref<Hazel::Shader> m_TriangleShader = nullptr;
	Hazel::Ref<Hazel::VertexArray> m_SquareVertexArray = nullptr;
	Hazel::Ref<Hazel::Shader> m_SquareShader = nullptr;

	Hazel::OrtographicCamera m_Camera{-1.6f, 1.6f, -0.9f, 0.9f};
	glm::vec3 m_CameraPosition{0.0f};
	float m_CameraMoveSpeed = 5.0f;
	float m_CameraRotation = 0.0f;
	float m_CameraRotationSpeed = 180.0f;
	glm::vec3 m_SquarePosition{0.0f};
	float m_SquareMovementSpeed = 2.0f;
	glm::vec3 m_SquareColor{ 0.2f, 0.2f, 0.2f };
};

class Sandbox : public Hazel::Application 
{
public:
	Sandbox() 
	{
		PushLayer(Hazel::LayerStack::MakeLayerPtr<ExampleLayer>());
	}

	~Sandbox() = default;
};

Hazel::RawRef<Hazel::Application> Hazel::CreateApplication() 
{
	return new Sandbox();
}