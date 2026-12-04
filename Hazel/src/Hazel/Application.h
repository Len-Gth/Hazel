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
#include "Renderer/OrtographicCamera.h"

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

	private:
		LayerStack m_LayerStack{};
		Scope<Window> m_Window{};
		RawRef<ImGuiLayer> m_ImGuiLayer; // [TODO]: Make this smart pointer or &reference.
		bool m_Running = true;

		float m_LastFrameTime = 0.0f;
	private:
		static RawRef<Application> s_Instance;
	};

	[[nodiscard]] RawRef<Application> CreateApplication();
}