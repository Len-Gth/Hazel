#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Core/KeyCodes.hpp"
#include "Hazel/Core/MouseCodes.hpp"

#include <utility>

namespace Hazel
{
	class Input
	{
	protected:
		Input() = default;
	public:
		Input(const Input&) = delete;
		Input& operator=(const Input&) = delete;

		inline static auto IsKeyPressed(KeyCode keycode) { return s_Instance->IsKeyPressed_Impl(keycode); }

		inline static auto IsMouseButtonPressed(MouseCode button) { return s_Instance->IsMouseButtonPressed_Impl(button); }
		inline static auto GetMousePos() { return s_Instance->GetMousePos_Impl(); }
		inline static auto GetMouseX() { return s_Instance->GetMouseX_Impl(); }
		inline static auto GetMouseY() { return s_Instance->GetMouseY_Impl(); }

		static Scope<Input> Create();

	protected:
		virtual bool IsKeyPressed_Impl(KeyCode keycode) = 0;

		virtual bool IsMouseButtonPressed_Impl(MouseCode button) = 0;
		virtual std::pair<float, float> GetMousePos_Impl() = 0;
		virtual float GetMouseX_Impl() = 0;
		virtual float GetMouseY_Impl() = 0;
	private:
		static Scope<Input> s_Instance;
	};
}