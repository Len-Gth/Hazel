#include <Hazel.h>

#include <imgui/imgui.h>
#include <glm/glm.hpp>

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
			std::shared_ptr<Hazel::VertexBuffer> TriangleVertexBuffer(Hazel::Renderer::CreateVertexBuffer(
				vertices.data(),
				static_cast<uint32_t>(sizeof(vertices))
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
			auto indices = std::to_array<uint32_t>({ 0, 1, 2 });
			std::shared_ptr<Hazel::IndexBuffer> TriangleIndexBuffer(Hazel::Renderer::CreateIndexBuffer(
				indices.data(),
				static_cast<uint32_t>(indices.size())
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

				out vec3 v_Position;
				out vec4 v_Color;

				void main()
				{
					v_Position = a_Position;
					v_Color = a_Color;
					gl_Position = u_ViewProjection * vec4(a_Position, 1.0);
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
				-0.75f, -0.75f, 0.0f,
				 0.75f, -0.75f, 0.0f,
				 0.75f,  0.75f, 0.0f,
				-0.75f,  0.75f, 0.0f
				});
			std::shared_ptr<Hazel::VertexBuffer> SquareVertexBuffer(Hazel::Renderer::CreateVertexBuffer(
				vertices.data(),
				static_cast<uint32_t>(sizeof(vertices))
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
			auto indices = std::to_array<uint32_t>({
				0, 1, 2,
				2, 3, 0
				});
			std::shared_ptr<Hazel::IndexBuffer> SquareIndexBuffer(Hazel::Renderer::CreateIndexBuffer(
				indices.data(),
				static_cast<uint32_t>(indices.size())
			));

			// Link Square IndexBuffer to the VertexArray
			m_SquareVertexArray->SetIndexBuffer(SquareIndexBuffer);
		}

		{
			std::string SquareVertexSrc = R"(
				#version 330 core

				layout(location = 0) in vec3 a_Position;

				uniform mat4 u_ViewProjection;

				void main()
				{
					gl_Position = u_ViewProjection * vec4(a_Position, 1.0);
				}
			)";

			std::string SquareFragmentSrc = R"(
				#version 330 core

				layout(location = 0) out vec4 color;

				void main()
				{
					color = vec4(0.3, 0.3, 0.3, 1.0);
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

		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_A))
			m_CameraPosition.x -= m_CameraMoveSpeed * timestep;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_D))
			m_CameraPosition.x += m_CameraMoveSpeed * timestep;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_S))
			m_CameraPosition.y -= m_CameraMoveSpeed * timestep;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_W))
			m_CameraPosition.y += m_CameraMoveSpeed * timestep;

		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_Q))
			m_CameraRotation += m_CameraRotationSpeed * timestep;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_E))
			m_CameraRotation -= m_CameraRotationSpeed * timestep;

		//////////////////////////
		// RENDERER TIME /////////
		//////////////////////////

		Hazel::Renderer::SetClearColor({ 0.1f, 0.1f, 0.1f, 1 });
		Hazel::Renderer::Clear();

		m_Camera.SetPosition(m_CameraPosition);
		m_Camera.SetRotation(m_CameraRotation);

		Hazel::Renderer::BeginScene(m_Camera);

		// Draw Square
		Hazel::Renderer::Submit(m_SquareShader, m_SquareVertexArray);
		//Draw Triangle
		Hazel::Renderer::Submit(m_TriangleShader, m_TriangleVertexArray);

		Hazel::Renderer::EndScene();
	}

	void OnImGuiRender() override
	{

	}

	void OnEvent(Hazel::Event& event) override
	{

	}

private:
	std::shared_ptr<Hazel::VertexArray> m_TriangleVertexArray = nullptr;
	std::shared_ptr<Hazel::Shader> m_TriangleShader = nullptr;
	std::shared_ptr<Hazel::VertexArray> m_SquareVertexArray = nullptr;
	std::shared_ptr<Hazel::Shader> m_SquareShader = nullptr;

	Hazel::OrtographicCamera m_Camera{-1.6f, 1.6f, -0.9f, 0.9f};
	glm::vec3 m_CameraPosition{0.0f};
	float m_CameraMoveSpeed = 5.0f;
	float m_CameraRotation = 0.0f;
	float m_CameraRotationSpeed = 180.0f;
};

class Sandbox : public Hazel::Application 
{
public:
	Sandbox() 
	{
		PushLayer(new ExampleLayer());
	}

	~Sandbox() = default;
};

Hazel::Application* Hazel::CreateApplication() 
{
	return new Sandbox();
}