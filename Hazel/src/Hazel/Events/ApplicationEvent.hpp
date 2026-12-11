#pragma once

#include "Event.hpp"

namespace Hazel 
{
	class HAZEL_API WindowResizeEvent : public Event 
	{
	public:
		WindowResizeEvent(int width, int height)
			: m_Width(width), m_Height(height) 
		{ }
		~WindowResizeEvent() override = default;

		inline int GetWidth() { return m_Width; }
		inline int GetHeight() { return m_Height; }

		std::string ToString() const override 
		{
			std::stringstream ss;
			ss << "WindowResizeEvent: " << m_Width << ", " << m_Height;
			return ss.str();
		}

		EVENT_CLASS_TYPE(WindowResize)
		EVENT_CLASS_CATEGORY(EventCategoryApplication)

	private:
		int m_Width;
		int m_Height;
	};

	class HAZEL_API WindowCloseEvent : public Event 
	{
	public:
		WindowCloseEvent() = default; // [TODO]: To be implemented
		~WindowCloseEvent() override = default;

		EVENT_CLASS_TYPE(WindowClose)
		EVENT_CLASS_CATEGORY(EventCategoryApplication)
	};

	class HAZEL_API WindowMinimizedEvent : public Event
	{
	public:
		WindowMinimizedEvent(bool minimized)
			: m_Minimized(minimized)
		{ }
		~WindowMinimizedEvent() override = default;

		inline bool IsMinimized() { return m_Minimized; }

		std::string ToString() const override
		{
			std::stringstream ss;
			ss << "WindowMinimizedEvent: " << std::boolalpha << m_Minimized;
			return ss.str();
		}

		EVENT_CLASS_TYPE(WindowMinimized)
		EVENT_CLASS_CATEGORY(EventCategoryApplication)

	private:
		bool m_Minimized;
	};

	class HAZEL_API AppTickEvent : public Event {
	public:
		AppTickEvent() = default; // [TODO]: To be implemented
		~AppTickEvent() override = default;

		EVENT_CLASS_TYPE(AppTick)
		EVENT_CLASS_CATEGORY(EventCategoryApplication)
	};

	class HAZEL_API AppUpdateEvent : public Event {
	public:
		AppUpdateEvent() = default; // [TODO]: To be implemented
		~AppUpdateEvent() override = default; 

		EVENT_CLASS_TYPE(AppUpdate)
		EVENT_CLASS_CATEGORY(EventCategoryApplication)
	};

	class HAZEL_API AppRenderEvent : public Event {
	public:
		AppRenderEvent() = default; // [TODO]: To be implemented
		~AppRenderEvent() override = default;

		EVENT_CLASS_TYPE(AppRender)
		EVENT_CLASS_CATEGORY(EventCategoryApplication)
	};
}