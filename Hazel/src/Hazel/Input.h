#pragma once

#include "Core.h"

#include <utility>

namespace Hazel
{
	class HAZEL_API Input
	{
	public:
		inline static auto IsKeyPressed(int keycode) { return s_Instance->IsKeyPressedImpl(keycode); }

		inline static auto IsMouseButtonPressed(int button) { return s_Instance->IsMouseButtonPressedImpl(button); }
		inline static auto GetMousePos() { return s_Instance->GetMousePosImpl(); }
		inline static auto GetMouseX() { return s_Instance->GetMouseXImpl(); }
		inline static auto GetMouseY() { return s_Instance->GetMouseYImpl(); }

	protected:
		virtual bool IsKeyPressedImpl(int keycode) = 0;

		virtual bool IsMouseButtonPressedImpl(int button) = 0;
		virtual std::pair<float, float> GetMousePosImpl() = 0;
		virtual float GetMouseXImpl() = 0;
		virtual float GetMouseYImpl() = 0;
	private:
		static RawPtr<Input> s_Instance;
	};
}