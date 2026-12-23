#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Core/LayerStack.hpp"
#include "Hazel/Core/Window.hpp"
#include "Hazel/Events/ApplicationEvent.hpp"
#include "Hazel/ImGui/ImGuiLayer.hpp"

int main(int argc, Hazel::RawArrPtr<Hazel::RawArrPtr<char>> argv);

namespace Hazel 
{
	class Application
	{
	public:
		Application();
		virtual ~Application();
		void OnEvent(Event& e);

		void PushLayer(LayerStack::LayerPtr layer);
		void PushOverlay(LayerStack::LayerPtr overlay);

		inline Window& GetWindow() { return *m_Window; }
		inline static Application& Get() { return *s_Instance; }

	private:
		void Run();

		bool OnWindowClose(WindowCloseEvent& e);
		bool OnWindowResize(WindowResizeEvent& e);
		bool OnWindowMinimized(WindowMinimizedEvent& e);

	private:
		Scope<Window> m_Window{};
		LayerStack m_LayerStack{};
		RawPtr<ImGuiLayer> m_ImGuiLayer; // [TODO]: Make this smart pointer or &reference.
		bool m_Running = true;
		bool m_Minimized = false;

		float m_LastFrameTime = 0.0f;
	private:
		static RawPtr<Application> s_Instance;
		friend int ::main(int argc, RawArrPtr<RawArrPtr<char>> argv);
	};

	[[nodiscard]] RawPtr<Application> CreateApplication();
}