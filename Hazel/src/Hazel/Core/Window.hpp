#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Events/Event.hpp"

#include <functional>
#include <string_view>

namespace Hazel
{
	struct WindowProps
	{
		std::string_view Title = "Hazel Engine";
		int Width = 1200;
		int Height = 720;
	};

	class Window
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

		static Scope<Window> Create(const WindowProps& props = WindowProps{});
	};
}