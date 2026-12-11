#pragma once

#include "Hazel/Core/Window.hpp"
#include "Hazel/Renderer/GraphicsContext.hpp"

#include <GLFW/glfw3.h>

namespace Hazel
{
	class WindowsWindow : public Window
	{
	public:
		WindowsWindow(const WindowProps& props);
		virtual ~WindowsWindow();

		void OnUpdate() override;
		inline int GetWidth() const override { return m_Data.Width; }
		inline int GetHeight() const override { return m_Data.Height; }

		inline void SetEventCallBack(const EventCallBackFn& callback) override { m_Data.EventCallback = callback; }
		void SetVSync(bool enabled) override;
		inline bool IsVSync() const override { return m_Data.VSync; }

		inline RawPtr<void> GetNativeWindow() const override { return m_Window; }

	private:
		virtual void Init(const WindowProps& props);
		virtual void Shutdown();

	private:
		RawPtr<GLFWwindow> m_Window;
		RawPtr<GraphicsContext> m_Context;

		struct WindowData
		{
			std::string Title{};
			int Width{};
			int Height{};
			bool VSync{};

			EventCallBackFn EventCallback{};
		};

		WindowData m_Data;
	};
}