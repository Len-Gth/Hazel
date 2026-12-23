#include "hzpch.hpp"
#include "Application.hpp"

#include "Hazel/Core/Log.hpp"
#include "Hazel/Core/Input.hpp"
#include "Hazel/Core/Timestep.hpp"
#include "Hazel/Renderer/Renderer.hpp"

#include <glfw/glfw3.h>

namespace Hazel 
{
	RawPtr<Application> Application::s_Instance = nullptr;

	Application::Application() 
	{
		HZ_PROFILE_FUNCTION();

		HZ_CORE_ASSERT(!s_Instance, "Application already exists!");
		s_Instance = this;

		m_Window = Scope<Window>(Window::Create(WindowProps{}));
		m_Window->SetEventCallBack(HZ_BIND_EVENT_FN(OnEvent));

		m_ImGuiLayer = MakeRawPtr<ImGuiLayer>();
		PushOverlay(LayerStack::LayerPtr(m_ImGuiLayer));
	}

	Application::~Application()
	{
		HZ_PROFILE_FUNCTION();

		Renderer::Shutdown();
	}

	void Application::Run() {
		HZ_PROFILE_FUNCTION();

		while (m_Running)
		{
			HZ_PROFILE_SCOPE("RunLoop");

			float time = static_cast<float>(glfwGetTime());
			Timestep timestep(time - m_LastFrameTime);
			m_LastFrameTime = time;

			if (not m_Minimized)
			{
				{
					HZ_PROFILE_SCOPE("LayerStack OnUpdate");

					for (auto& layer : m_LayerStack)
						layer->OnUpdate(timestep);
				}
				{
					HZ_PROFILE_SCOPE("LayerStack OnImGuiRender");

					m_ImGuiLayer->Begin();
					for (auto& layer : m_LayerStack)
						layer->OnImGuiRender();
					m_ImGuiLayer->End();
				}
			}

			m_Window->OnUpdate();
		}
	}

	void Application::OnEvent(Event& e)
	{
		HZ_PROFILE_FUNCTION();

		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<WindowCloseEvent>(HZ_BIND_EVENT_FN(OnWindowClose));
		dispatcher.Dispatch<WindowResizeEvent>(HZ_BIND_EVENT_FN(OnWindowResize));
		dispatcher.Dispatch<WindowMinimizedEvent>(HZ_BIND_EVENT_FN(OnWindowMinimized));

		for (auto it = m_LayerStack.rbegin(); it != m_LayerStack.rend(); it++)
		{
			(*it)->OnEvent(e);
			if (e.Handled())
				break;
		}
	}

	void Application::PushLayer(LayerStack::LayerPtr layer)
	{
		HZ_PROFILE_FUNCTION();

		m_LayerStack.PushLayer(std::move(layer));
	}

	void Application::PushOverlay(LayerStack::LayerPtr overlay)
	{
		HZ_PROFILE_FUNCTION();

		m_LayerStack.PushOverlay(std::move(overlay));
	}

	bool Application::OnWindowClose(WindowCloseEvent& e)
	{
		m_Running = false;
		return true;
	}

	bool Application::OnWindowResize(WindowResizeEvent& e)
	{
		HZ_PROFILE_FUNCTION();

		Renderer::OnWindowResize(e.GetWidth(), e.GetHeight());
		return false;
	}

	bool Application::OnWindowMinimized(WindowMinimizedEvent& e)
	{
		m_Minimized = e.IsMinimized();
		return false;
	}
}