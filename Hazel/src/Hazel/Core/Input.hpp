#pragma once

#include "Hazel/Core/Core.hpp"

#include <utility>

namespace Hazel
{
	class HAZEL_API Input
	{
	protected:
		Input() = default;
	public:
		Input(const Input&) = delete;
		Input& operator=(const Input&) = delete;

		inline static auto IsKeyPressed(int keycode) { return s_Instance->IsKeyPressed_Impl(keycode); }

		inline static auto IsMouseButtonPressed(int button) { return s_Instance->IsMouseButtonPressed_Impl(button); }
		inline static auto GetMousePos() { return s_Instance->GetMousePos_Impl(); }
		inline static auto GetMouseX() { return s_Instance->GetMouseX_Impl(); }
		inline static auto GetMouseY() { return s_Instance->GetMouseY_Impl(); }

	protected:
		virtual bool IsKeyPressed_Impl(int keycode) = 0;

		virtual bool IsMouseButtonPressed_Impl(int button) = 0;
		virtual std::pair<float, float> GetMousePos_Impl() = 0;
		virtual float GetMouseX_Impl() = 0;
		virtual float GetMouseY_Impl() = 0;
	private:
		static RawPtr<Input> s_Instance;
	};
}