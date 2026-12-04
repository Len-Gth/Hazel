#pragma once

#include "hzpch.h"
#include "Hazel/Core.h"

#include <spdlog/fmt/ostr.h>

namespace Hazel
{
	enum class EventType 
	{
		None = 0,
		WindowClose, WindowResize, WindowFocus, WindowLostFocus, WindowMoved,
		AppTick, AppUpdate, AppRender,
		KeyPressed, KeyReleased, KeyTyped,
		MouseButtonPressed, MouseButtonReleased, MouseMoved, MouseScrolled
	};

	enum EventCategory 
	{
		None = 0,
		EventCategoryApplication = BIT(0),
		EventCategoryInput = BIT(1),
		EventCategoryKeyboard = BIT(2),
		EventCategoryMouse = BIT(3),
		EventCategoryMouseButton = BIT(4)
	};

	#define EVENT_CLASS_TYPE(type) \
		inline static constexpr EventType GetStaticType() { return EventType::type; } \
		virtual EventType GetEventType() const override { return GetStaticType(); } \
		virtual RawArrRef<const char> GetName() const override { return #type; }

	#define EVENT_CLASS_CATEGORY(category) \
		virtual int GetCategoryFlags() const override { return category; }

	class HAZEL_API Event 
	{
		friend class EventDispatcher;

	public:
		virtual ~Event() = default;

		virtual EventType GetEventType() const = 0;
		virtual RawArrRef<const char> GetName() const = 0;
		virtual int GetCategoryFlags() const = 0;
		virtual std::string ToString() const { return GetName(); }

		inline bool IsInCategory(EventCategory category) const
		{
			return GetCategoryFlags() & category;
		}
		inline bool Handled() const { return m_Handled; }

	protected:
		bool m_Handled = false;
	};

	template <typename T, typename F>
	concept is_EventCallback = 
		std::derived_from<T, Event> &&
		std::invocable<F, T&> &&
		std::same_as<std::invoke_result_t<F, T&>, bool>;

	class EventDispatcher 
	{
	public:
		EventDispatcher(Event& event)
			: m_Event(event) 
		{ }

		template<typename T, typename F>
		requires is_EventCallback<T, F>
		bool Dispatch(F&& func) 
		{
			if (m_Event.GetEventType() == T::GetStaticType()) 
			{
				m_Event.m_Handled = func(*static_cast<RawPtr<T>>(&m_Event));
				return true;
			}
			return false;
		}

	private:
		Event& m_Event;
	};

	inline std::ostream& operator<<(std::ostream& os, const Event& e)
	{
		return os << e.ToString();
	}
}

template <>
struct fmt::formatter<Hazel::Event> : fmt::ostream_formatter {};