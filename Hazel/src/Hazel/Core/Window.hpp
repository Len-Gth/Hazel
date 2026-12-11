#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Events/Event.hpp"

#include <functional>

namespace Hazel
{
	struct WindowProps
	{
		std::string Title;
		int Width;
		int Height;

		WindowProps(const std::string& title = "Hazel Engine",
					int width = 1200,
					int height = 720)
			: Title(title), Width(width), Height(height) 
		{}
	};

	class HAZEL_API Window
	{
	public:
		using EventCallBackFn = std::function<void(Event&)>;

		inline Window() = default;
		inline virtual ~Window() = default;

		virtual void OnUpdate() = 0;

		virtual int GetWidth() const = 0;
		virtual int GetHeight() const = 0;

		virtual void SetEventCallBack(const EventCallBackFn& callback) = 0;
		virtual void SetVSync(bool enabled) = 0;
		virtual bool IsVSync() const = 0;

		virtual RawPtr<void> GetNativeWindow() const = 0;

		static RawPtr<Window> Create(const WindowProps& props = WindowProps{});
	};
}