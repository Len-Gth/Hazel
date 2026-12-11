#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Core/LayerStack.hpp"
#include "Hazel/Core/Window.hpp"
#include "Hazel/Events/ApplicationEvent.hpp"
#include "Hazel/ImGui/ImGuiLayer.hpp"
#include "Hazel/Renderer/Shader.hpp"
#include "Hazel/Renderer/Buffer.hpp"
#include "Hazel/Renderer/VertexArray.hpp"
#include "Hazel/Renderer/OrtographicCamera.hpp"

namespace Hazel 
{
	class HAZEL_API Application
	{
	public:
		Application();
		virtual ~Application();
		void Run();
		void OnEvent(Event& e);

		void PushLayer(LayerStack::LayerPtr layer);
		void PushOverlay(LayerStack::LayerPtr overlay);

		inline Window& GetWindow() { return *m_Window; }
		inline static Application& Get() { return *s_Instance; }

	private:
		bool OnWindowClose(WindowCloseEvent& e);
		bool OnWindowResize(WindowResizeEvent& e);
		bool OnWindowMinimized(WindowMinimizedEvent& e);

	private:
		LayerStack m_LayerStack{};
		Scope<Window> m_Window{};
		RawPtr<ImGuiLayer> m_ImGuiLayer; // [TODO]: Make this smart pointer or &reference.
		bool m_Running = true;
		bool m_Minimized = false;

		float m_LastFrameTime = 0.0f;
	private:
		static RawPtr<Application> s_Instance;
	};

	[[nodiscard]] RawPtr<Application> CreateApplication();
}