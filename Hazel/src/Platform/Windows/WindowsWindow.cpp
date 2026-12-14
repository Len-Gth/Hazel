#include "hzpch.hpp"
#include "WindowsWindow.hpp"

#include "Hazel/Adapters/GLFWKeyCodesAdapter.hpp"
#include "Hazel/Events/ApplicationEvent.hpp"
#include "Hazel/Events/MouseEvent.hpp"
#include "Hazel/Events/KeyEvent.hpp"

#include "Platform/OpenGL/OpenGLContext.hpp"

namespace Hazel
{
	static int8_t s_GLFWwindowCount = 0;

	static void GLFWErrorCallback(int error, RawArrRef<const char> description)
	{
		HZ_CORE_ERROR("GLFW Error [{0}]: {1}", error, description);
	}

	RawPtr<Window> Window::Create(const WindowProps& props)
	{
		return new WindowsWindow(props);
	}

	WindowsWindow::WindowsWindow(const WindowProps& props)
	{
		Init(props);
	}

	WindowsWindow::~WindowsWindow()
	{
		Shutdown();
	}

	void WindowsWindow::Init(const WindowProps& props)
	{
		m_Data.Title = props.Title;
		m_Data.Width = props.Width;
		m_Data.Height = props.Height;

		HZ_CORE_INFO("Creating window {0} ({1} {2})", props.Title, props.Width, props.Height);

		if (s_GLFWwindowCount == 0)
		{
			HZ_CORE_INFO("Initializing GLFW...");
			int success = glfwInit();
			HZ_CORE_ASSERT(success, "Could not initialize GLFW!");
			glfwSetErrorCallback(GLFWErrorCallback);
			HZ_CORE_INFO("GLFW initialized!");
		}

		m_Window = glfwCreateWindow(props.Width, props.Height, m_Data.Title.c_str(), nullptr, nullptr);
		s_GLFWwindowCount++;

		m_Context = new OpenGLContext(m_Window);
		m_Context->Init();

		glfwSetWindowUserPointer(m_Window, &m_Data);
		SetVSync(true);

		// Set GLFW callbacks
		glfwSetWindowSizeCallback(m_Window, [](RawPtr<GLFWwindow> window, int width, int height)
			{
				WindowData& data = *static_cast<RawPtr<WindowData>>(glfwGetWindowUserPointer(window));

				data.Width = width;
				data.Height = height;

				WindowResizeEvent event(width, height);
				data.EventCallback(event);
			}
		);

		glfwSetWindowCloseCallback(m_Window, [](RawPtr<GLFWwindow> window)
			{
				WindowData& data = *static_cast<RawPtr<WindowData>>(glfwGetWindowUserPointer(window));
				WindowCloseEvent event;
				data.EventCallback(event);
			}
		);

		glfwSetKeyCallback(m_Window, [](RawPtr<GLFWwindow> window, int key, int scancode, int action, int mod)
			{
				WindowData& data = *static_cast<RawPtr<WindowData>>(glfwGetWindowUserPointer(window));

				switch (action)
				{
					case GLFW_PRESS:
					{
						KeyPressedEvent event(FromGLFWKeycode(key), 0);
						data.EventCallback(event);
						break;
					}
					case GLFW_RELEASE:
					{
						KeyReleasedEvent event(FromGLFWKeycode(key));
						data.EventCallback(event);
						break;
					}
					case GLFW_REPEAT:
					{
						KeyPressedEvent event(FromGLFWKeycode(key), 1);
						data.EventCallback(event);
						break;
					}
				}
			}
		);

		glfwSetCharCallback(m_Window, [](RawPtr<GLFWwindow> window, unsigned int keycode)
			{
				WindowData& data = *static_cast<RawPtr<WindowData>>(glfwGetWindowUserPointer(window));

				KeyTypedEvent event(FromGLFWKeycode(keycode));
				data.EventCallback(event);
			}
		);

		glfwSetMouseButtonCallback(m_Window, [](RawPtr<GLFWwindow> window, int button, int action, int mods)
			{
				WindowData& data = *static_cast<RawPtr<WindowData>>(glfwGetWindowUserPointer(window));

				switch (action)
				{
					case GLFW_PRESS:
					{
						MouseButtonPressedEvent event(FromGLFWMBCode(button));
						data.EventCallback(event);
						break;
					}
					case GLFW_RELEASE:
					{
						MouseButtonReleasedEvent event(FromGLFWMBCode(button));
						data.EventCallback(event);
						break;
					}
				}
			}
		);

		glfwSetScrollCallback(m_Window, [](RawPtr<GLFWwindow> window, double xOffset, double yOffset)
			{
				WindowData& data = *static_cast<RawPtr<WindowData>>(glfwGetWindowUserPointer(window));
				
				MouseScrolledEvent event(static_cast<float>(xOffset), static_cast<float>(yOffset));
				data.EventCallback(event);	
			}
		);

		glfwSetCursorPosCallback(m_Window, [](RawPtr<GLFWwindow> window, double xPos, double yPos)
			{
				WindowData& data = *static_cast<RawPtr<WindowData>>(glfwGetWindowUserPointer(window));

				MouseMovedEvent event(static_cast<float>(xPos), static_cast<float>(yPos));
				data.EventCallback(event);
			}
		);

		glfwSetWindowIconifyCallback(m_Window, [](RawPtr<GLFWwindow> window, int iconified)
			{
				WindowData& data = *static_cast<RawPtr<WindowData>>(glfwGetWindowUserPointer(window));

				WindowMinimizedEvent event(static_cast<bool>(iconified));
				data.EventCallback(event);
			}
		);
	}

	void WindowsWindow::Shutdown()
	{
		glfwDestroyWindow(m_Window);

		if (--s_GLFWwindowCount == 0)
		{
			HZ_CORE_INFO("Terminating GLFW");
			glfwTerminate();
		}
	}

	void WindowsWindow::OnUpdate()
	{
		glfwPollEvents();
		m_Context->SwapBuffers();
	}

	void WindowsWindow::SetVSync(bool enabled) 
	{
		if (enabled)
			glfwSwapInterval(1);
		else
			glfwSwapInterval(0);

		m_Data.VSync = enabled;
	}
}