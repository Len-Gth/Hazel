#pragma once

#include "Core.h"
#include "LayerStack.h"
#include "Window.h"
#include "Events/Event.h"
#include "Events/ApplicationEvent.h"

#include "ImGui/ImGuiLayer.h"

#include "Renderer/Shader.h"
#include "Renderer/Buffer.h"
#include "Renderer/VertexArray.h"

namespace Hazel 
{
	class HAZEL_API Application
	{
	public:
		Application();
		virtual ~Application();
		void Run();
		void OnEvent(Event& e);

		void PushLayer(Layer* layer);
		void PushOverlay(Layer* overlay);

		inline Window& GetWindow() { return *m_Window; }
		inline static Application& Get() { return *s_Instance; }

	private:
		bool OnWindowClose(WindowCloseEvent& e);

		LayerStack m_LayerStack;
		std::unique_ptr<Window> m_Window;
		ImGuiLayer* m_ImGuiLayer;
		bool m_Running = true;

		std::unique_ptr<VertexArray> m_TriangleVertexArray;
		std::unique_ptr<Shader> m_TriangleShader;
		std::unique_ptr<VertexArray> m_SquareVertexArray;
		std::unique_ptr<Shader> m_SquareShader;
	private:
		static Application* s_Instance;
	};

	Application* CreateApplication();
}