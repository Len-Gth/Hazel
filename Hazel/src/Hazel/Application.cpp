#include "hzpch.h"
#include "Application.h"

#include "Log.h"
#include "Input.h"
#include "Renderer/Renderer.h"
#include "Adapters/GLShaderDataTypeAdapter.h"

#include <glad/glad.h>

namespace Hazel 
{
	Application* Application::s_Instance = nullptr;

	Application::Application() 
	{
		HZ_CORE_ASSERT(!s_Instance, "Application already exists!");
		s_Instance = this;

		Renderer::SetAPI(RendererAPI::OpenGL);

		m_Window = std::unique_ptr<Window>(Window::Create());
		m_Window->SetEventCallBack(BIND_EVENT_FN(OnEvent));

		m_ImGuiLayer = new ImGuiLayer();
		PushOverlay(m_ImGuiLayer);

		//////////////////////////
		// TRIANGLE CREATION /////
		//////////////////////////
		
		// Create Triangle VertexArray
		m_TriangleVertexArray.reset(Renderer::CreateVertexArray());
		
		{
			// Create Triangle VertexBuffer + BufferLayout
			auto vertices = std::to_array<float>({
				-0.5f, -0.5f, 0.0f, 0.8f, 0.2f, 0.8f, 1.0f,
				 0.5f, -0.5f, 0.0f, 0.2f, 0.3f, 0.8f, 1.0f,
				 0.0f,  0.5f, 0.0f, 0.8f, 0.8f, 0.2f, 1.0f
				});
			std::shared_ptr<VertexBuffer> TriangleVertexBuffer(Renderer::CreateVertexBuffer(vertices.data(), (uint32_t)sizeof(vertices)));
			BufferLayout layout = {
				{ ShaderDataType::Float3, "a_Position" },
				{ ShaderDataType::Float4, "a_Color" }
			};
			TriangleVertexBuffer->SetLayout(layout);

			// Link Triangle VertexBuffer to the VertexArray
			m_TriangleVertexArray->AddVertexBuffer(TriangleVertexBuffer);
		}

		{
			// Create Triangle IndexBuffer
			auto indices = std::to_array<uint32_t>({ 0, 1, 2 });
			std::shared_ptr<IndexBuffer> TriangleIndexBuffer(Renderer::CreateIndexBuffer(indices.data(), static_cast<uint32_t>(indices.size())));

			// Link Triangle IndexBuffer to the VertexArray
			m_TriangleVertexArray->SetIndexBuffer(TriangleIndexBuffer);
		}

		{
			std::string TriangleVertexSrc = R"(
				#version 330 core

				layout(location = 0) in vec3 a_Position;
				layout(location = 1) in vec4 a_Color;

				out vec3 v_Position;
				out vec4 v_Color;

				void main()
				{
					v_Position = a_Position;
					v_Color = a_Color;
					gl_Position = vec4(a_Position, 1.0);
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

			m_TriangleShader.reset(Renderer::CreateShader(TriangleVertexSrc, TriangleFragmentSrc));
		}

		//////////////////////////
		// SQUARE CREATION ///////
		//////////////////////////

		// Create Square VertexArray
		m_SquareVertexArray.reset(Renderer::CreateVertexArray());

		{
			// Create Square VertexBuffer + BufferLayout
			auto vertices = std::to_array<float>({
				-0.75f, -0.75f, 0.0f,
				 0.75f, -0.75f, 0.0f,
				 0.75f,  0.75f, 0.0f,
				-0.75f,  0.75f, 0.0f
				});
			std::shared_ptr<VertexBuffer> SquareVertexBuffer(Renderer::CreateVertexBuffer(vertices.data(), (uint32_t)sizeof(vertices)));
			BufferLayout layout = {
				{ ShaderDataType::Float3, "a_Position" }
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
			std::shared_ptr<IndexBuffer> SquareIndexBuffer(Renderer::CreateIndexBuffer(indices.data(), static_cast<uint32_t>(indices.size())));

			// Link Square IndexBuffer to the VertexArray
			m_SquareVertexArray->SetIndexBuffer(SquareIndexBuffer);
		}

		{
			std::string SquareVertexSrc = R"(
				#version 330 core

				layout(location = 0) in vec3 a_Position;

				void main()
				{
					gl_Position = vec4(a_Position, 1.0);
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

			m_SquareShader.reset(Renderer::CreateShader(SquareVertexSrc, SquareFragmentSrc));
		}
	}

	Application::~Application() 
	{ }

	void Application::Run() {
		while (m_Running)
		{
			glClearColor(.1f, .1f, .1f, 1);
			glClear(GL_COLOR_BUFFER_BIT);

			// Draw Square
			m_SquareShader->Bind();
			m_SquareVertexArray->Bind();
			glDrawElements(GL_TRIANGLES, m_SquareVertexArray->GetIndexBuffer()->GetCount(), GL_UNSIGNED_INT, nullptr);

			//Draw Triangle
			m_TriangleShader->Bind();
			m_TriangleVertexArray->Bind();
			glDrawElements(GL_TRIANGLES, m_TriangleVertexArray->GetIndexBuffer()->GetCount(), GL_UNSIGNED_INT, nullptr);

			for (auto* layer : m_LayerStack)
				layer->OnUpdate();

			m_ImGuiLayer->Begin();
			for (auto* layer : m_LayerStack)
				layer->OnImGuiRender();
			m_ImGuiLayer->End();

			m_Window->OnUpdate();
		}
	}

	void Application::OnEvent(Event& e)
	{
		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(OnWindowClose));

		for (auto it = m_LayerStack.end(); it != m_LayerStack.begin(); )
		{
			--it;
			(*it)->OnEvent(e);
			if (e.Handled())
				break;
		}
	}

	void Application::PushLayer(Layer* layer)
	{
		m_LayerStack.PushLayer(layer);
	}

	void Application::PushOverlay(Layer* overlay)
	{
		m_LayerStack.PushOverlay(overlay);
	}

	bool Application::OnWindowClose(WindowCloseEvent& e)
	{
		m_Running = false;
		return true;
	}
}